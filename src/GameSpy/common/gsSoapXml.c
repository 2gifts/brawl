#include <stdlib.h>
#include <stdio.h>
#include <internal/printf.h>
#include <types.h>
#include <string.h>
#include <GameSpy/common/gsXML.h>
#include <GameSpy/ghttp/ghttpConnection.h>
#include "src/GameSpy/common/gsStringUtil.h"

// Function bodies below are derived from https://github.com/jj-link/brawl, where each
// one was matched in a translation unit of its own. HYPOTHESIS: this unit spans
// several original source files, so its functions are not auto-inlined into one
// another; helpers the original inlined are marked inline.
// Checked: without this pragma 1 function in this unit stop matching.
#pragma auto_inline off

// TODO: clean up, give variables real names
/* jj_80363BDC */


static inline signed char get_char(const char *buf, int i)
{
    return buf[i];
}

static inline void set_char(char *buf, int i, char c)
{
    buf[i] = c;
}

/* jj_80365C7C */

typedef struct Buffer { char *data; int length; int capacity; int changed; } Buffer;

// TODO: clean up, give variables real names
static inline int reserve(Buffer *self, int capacity)
{
    char *data = gsirealloc(self->data, capacity);
    if (data == 0) return 0;
    if (data != self->data) self->data = data;
    self->capacity = capacity;
    return 1;
}
static inline int append_char(Buffer *self, char c)
{
    if (self->length >= self->capacity) {
        if (!reserve(self, self->capacity + 0x400)) return 0;
    }
    self->data[self->length] = c;
    self->length++;
    return 1;
}
static inline int append(Buffer *self, const char *str)
{
    int length = strlen(str);
    if (length == 0) return 1;
    while (self->capacity - self->length <= length) {
        if (!reserve(self, self->capacity + 0x400)) return 0;
    }
    strcpy(self->data + self->length, str);
    self->length += length;
    return 1;
}
static inline int open_tag(Buffer *self, const char *a, const char *b)
{
    if (!append_char(self, '<') || !append(self, a) || !append_char(self, ':') || !append(self, b) || !append_char(self, '>')) return 0;
    return 1;
}
static inline int close_tag(Buffer *self, const char *a, const char *b)
{
    if (!append_char(self, '<') || !append_char(self, '/') || !append(self, a) || !append_char(self, ':') || !append(self, b) || !append_char(self, '>')) return 0;
    return 1;
}

// The SOAP namespaces every request declares.
static const char* GS_XML_SOAP_DEFAULT_NAMESPACES[4] = {
    "SOAP-ENV=\"http://schemas.xmlsoap.org/soap/envelope/\"",
    "SOAP-ENC=\"http://schemas.xmlsoap.org/soap/encoding/\"",
    "xsi=\"http://www.w3.org/2001/XMLSchema-instance\"",
    "xsd=\"http://www.w3.org/2001/XMLSchema\""
};

// HYPOTHESIS: element layout from the offsets the parser code uses.
typedef struct GSIXmlElement {
    const unsigned char* mName;    // 0x0
    int mNameLen;         // 0x4
    const char* mValue;   // 0x8
    int mValueLen;        // 0xC
    int mAttributeIndex;  // 0x10
    int mParentIndex;     // 0x14
} GSIXmlElement;

// HYPOTHESIS: SDK string view {data, length}.
typedef struct GSIXmlString {
    const unsigned char* mData;  // 0x0
    int mLen;                    // 0x4
} GSIXmlString;


static inline int gsiXmlUtilSkipWhiteSpace(GSIXmlStreamReader* reader, char* buffer, int len, int* pos) {
    while (*pos < len) {
        if (strchr(" \t\r\n", buffer[*pos]) == NULL)
            return 1;
        (*pos)++;
    }
    return 0;
}

// HYPOTHESIS: the MSL locale fields the ctype tests read.
typedef struct XmlCtypeCmpt {
    char pad[8];
    const unsigned short* ctype_map_ptr;  // 0x8
} XmlCtypeCmpt;
typedef struct XmlLocale {
    char pad[0x38];
    XmlCtypeCmpt* ctype_cmpt_ptr;  // 0x38
} XmlLocale;
extern XmlLocale _current_locale;

// The MSL ctype tests, as static inlines so this unit's auto_inline off leaves them inline.
static inline int xml_isalnum(int value) {
    return value < 0 || value >= 256 ? 0 : _current_locale.ctype_cmpt_ptr->ctype_map_ptr[value] & 9;
}
static inline int xml_isdigit(int value) {
    return value < 0 || value >= 256 ? 0 : _current_locale.ctype_cmpt_ptr->ctype_map_ptr[value] & 8;
}


int fn_80367280(Buffer* self, const char* str);  // gsiXmlUtilWriteXmlSafeString

// HYPOTHESIS: the leading struct tm fields gsiSecondsToDate fills.
typedef struct XmlDate {
    int tm_sec;   // 0x0
    int tm_min;   // 0x4
    int tm_hour;  // 0x8
    int tm_mday;  // 0xC
    int tm_mon;   // 0x10
    int tm_year;  // 0x14
} XmlDate;
XmlDate* gsiSecondsToDate(const long long* timp);
long long gsiDateToSeconds(XmlDate* date);

static inline int xml_ucs2len(const unsigned short* str) {
    const unsigned short* p = str;
    while (*p++) {
    }
    return p - str - 1;
}

static inline int gsiXmlUtilWriteUnicodeString(Buffer* self, const unsigned short* str) {
    char utf8[4] = {0};
    int len = xml_ucs2len(str);
    int i;

    utf8[3] = '\0';
    for (i = 0; i < len; str++, i++) {
        int bytes = _UCS2CharToUTF8String(*str, utf8);
        utf8[bytes] = '\0';
        if (!fn_80367280(self, utf8))
            return 0;
    }
    return 1;
}

// HYPOTHESIS: attribute layout from the offsets the parser code uses.
typedef struct GSIXmlAttribute {
    GSIXmlString mName;   // 0x0
    GSIXmlString mValue;  // 0x8
    int mIndex;           // 0x10
    int mParentIndex;     // 0x14
} GSIXmlAttribute;

static inline int gsiXmlUtilParseValue(GSIXmlStreamReader* reader, char* buffer, int len, int* pos, GSIXmlString* strOut) {
    char* valueStart = NULL;

    if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
        return 0;
    {
        const unsigned char* p = (const unsigned char*)&buffer[*pos];
        if ((int)*p != (int)0x3C) {
            strOut->mData = p;
            valueStart = (char*)p;
        }
    }
    while (*pos < len) {
        if (buffer[*pos] == '<') {
            // HYPOTHESIS: the length address written as a byte offset; &strOut->mLen gets hoisted out of the loop.
            if (!fn_80363BDC(valueStart, (int*)((char*)strOut + 4)))
                return 0;
            return 1;
        }
        (*pos)++;
        strOut->mLen++;
    }
    return 0;
}

GSSoapTask* fn_803621B8(const char* URL, const char* service, GSXmlStreamWriter request, GSSoapCallbackFunc callback, void* userData);
int fn_803622B0(int request, int result, char* buffer, int bufferLen, void* param);
int gsiSoapTaskThink(void* taskData);
void fn_80362384(void* taskData);
void gsiSoapTaskCancel(void* taskData);
void gsiSoapTaskCallback(void* taskData, int result);
int gsiSoapTaskCleanup(void* taskData);
int _UCS2CharToUTF8String(UCS2Char theUCS2Char, UTF8String theUTF8String);
GSXmlStreamWriter fn_80362578(const char** namespaces, int count);
GSXmlStreamReader fn_80362C98(void);
int gsXmlParseBuffer(GSXmlStreamReader stream, char* data, int len);
void gsXmlFreeWriter(GSXmlStreamWriter stream);
void gsXmlFreeReader(GSXmlStreamReader stream);
int gsXmlCloseWriter(GSXmlStreamWriter stream);
void fn_80362F4C(void* elem);
void fn_80362F50(void* attr);
const char* gsXmlWriterGetData(GSXmlStreamWriter stream);
int gsXmlWriterGetDataLength(GSXmlStreamWriter stream);
int fn_80362F64(GSIXmlStreamReader* reader, char* buffer, int len, int* pos, int parentIndex);
int fn_80363840(GSIXmlStreamReader* reader, char* buffer, int len, int* pos, GSIXmlString* strOut);
int fn_80363A6C(GSIXmlStreamReader* reader, char* buffer, int len, int* pos, GSIXmlString* strOut);
int fn_80363BDC(char *buf, int *len);
int gsXmlWriteOpenTag(GSXmlStreamWriter stream, const char* ns, const char* tag);
int gsXmlWriteCloseTag(GSXmlStreamWriter stream, const char* ns, const char* tag);
int fn_803646CC(GSXmlStreamWriter stream, const char* ns, const char* tag, const char* value);
int fn_80364DAC(GSXmlStreamWriter stream, const char* ns, const char* tag, const unsigned short* value);
int fn_80365548(GSXmlStreamWriter stream, const char *a, const char *b, int value);
int fn_80365C7C(Buffer *self, const char *a, const char *b, double value);
int fn_803663AC(GSXmlStreamWriter stream, const char *a, const char *b, const unsigned char *data, int len);
int fn_80366B18(GSXmlStreamWriter stream, const char *a, const char *b, long long value);
int fn_80367280(Buffer* self, const char* str);
int gsXmlMoveToStart(GSXmlStreamReader stream);
int gsXmlMoveToNext(GSXmlStreamReader stream, const char* matchtag);
int gsXmlReadChildAsString(GSXmlStreamReader stream, const char* matchtag, const char** valueOut, int* lenOut);
int fn_803679BC(GSXmlStreamReader stream, const char* matchtag, char* valueOut, int maxLen);
int gsXmlReadChildAsInt(GSXmlStreamReader stream, const char* matchtag, int* valueOut);
int gsiXmlUtilTagMatches(const char* matchtag, void* element);

// TODO: clean up, give variables real names
GSSoapTask* fn_803621B8(const char* URL, const char* service, GSXmlStreamWriter request, GSSoapCallbackFunc callback, void* userData) {
    GSSoapTask* aSoapTask;
    GSTask* aCoreTask;

    aSoapTask = gsimalloc(sizeof(GSSoapTask));
    if (aSoapTask == NULL) {
        return NULL;
    }
    aSoapTask->mCallbackFunc = callback;
    aSoapTask->mCustomFunc = NULL;
    aSoapTask->mURL = URL;
    aSoapTask->mService = service;
    aSoapTask->mRequestSoap = request;
    aSoapTask->mPostData = NULL;
    aSoapTask->mResponseSoap = NULL;
    aSoapTask->mResponseBuffer = NULL;
    aSoapTask->mUserData = userData;
    aSoapTask->mRequestResult = 0;
    aSoapTask->mCompleted = 0;

    aCoreTask = fn_8035EA18();
    if (aCoreTask == NULL) {
        gsifree(aSoapTask);
        return NULL;
    }
    aCoreTask->mCallbackFunc = gsiSoapTaskCallback;
    aCoreTask->mExecuteFunc = fn_80362384;
    aCoreTask->mThinkFunc = gsiSoapTaskThink;
    aCoreTask->mCleanupFunc = gsiSoapTaskCleanup;
    aCoreTask->mCancelFunc = gsiSoapTaskCancel;
    aCoreTask->mTaskData = aSoapTask;
    aSoapTask->mCoreTask = aCoreTask;
    fn_8035E87C(aCoreTask, 0);
    return aSoapTask;
}

// TODO: clean up, give variables real names
int fn_803622B0(int request, int result, char* buffer, int bufferLen, void* param) {
    GSSoapTask* aSoapTask = param;
    GSXmlStreamReader reader;

    aSoapTask->mRequestResult = result;
    aSoapTask->mCompleted = 1;
    aSoapTask->mResponseBuffer = buffer;
    if (result == 0) {
        reader = fn_80362C98();
        aSoapTask->mResponseSoap = reader;
        if (reader == NULL) {
            aSoapTask->mRequestResult = 1;
        } else if (!gsXmlParseBuffer(reader, buffer, bufferLen)) {
            aSoapTask->mRequestResult = 7;
        }
    }
    return 0;
}

int gsiSoapTaskThink(void* taskData) {
    GSSoapTask* aSoapTask = taskData;

    if (aSoapTask->mCompleted) {
        return 4;
    }
    ghttpRequestThink(aSoapTask->mRequestId);
    return 1;
}

// TODO: clean up, give variables real names
void fn_80362384(void* taskData) {
    GSSoapTask* aSoapTask = taskData;
    void* post;

    post = ghttpNewPost();
    aSoapTask->mPostData = post;
    if (post == NULL) {
        aSoapTask->mCompleted = 1;
        aSoapTask->mRequestResult = 1;
        return;
    }
    ghttpPostSetAutoFree(post, 0);
    ghttpPostAddXml(aSoapTask->mPostData, aSoapTask->mRequestSoap);
    if (aSoapTask->mCustomFunc) {
        aSoapTask->mCustomFunc(aSoapTask->mPostData, aSoapTask->mUserData);
    }
    aSoapTask->mRequestId = ghttpGetExA(aSoapTask->mURL, aSoapTask->mService, NULL, 0, aSoapTask->mPostData, 0, 0, NULL,
                                        fn_803622B0, aSoapTask);
}

void gsiSoapTaskCancel(void* taskData) {
    GSSoapTask* aSoapTask = taskData;

    if (!aSoapTask->mCompleted) {
        if (aSoapTask->mRequestId >= 0) {
            ghttpCancelRequest(aSoapTask->mRequestId);
        }
        aSoapTask->mRequestResult = 0x12;
        aSoapTask->mCompleted = 1;
    }
}

void gsiSoapTaskCallback(void* taskData, int result) {
    GSSoapTask* aSoapTask = taskData;

    aSoapTask->mCallbackFunc(aSoapTask->mRequestResult, aSoapTask->mRequestSoap, aSoapTask->mResponseSoap, aSoapTask->mUserData);
}

int gsiSoapTaskCleanup(void* taskData) {
    GSSoapTask* aSoapTask = (GSSoapTask*)taskData;

    if (aSoapTask->mResponseSoap != NULL) {
        gsXmlFreeReader(aSoapTask->mResponseSoap);
    }
    if (aSoapTask->mResponseBuffer != NULL) {
        gsifree(aSoapTask->mResponseBuffer);
    }
    if (aSoapTask->mPostData != NULL) {
        ghttpFreePost(aSoapTask->mPostData);
    }
    gsifree(aSoapTask);
    return 1;
}

int _UCS2CharToUTF8String(UCS2Char theUCS2Char, UTF8String theUTF8String) {
    if (theUCS2Char <= 0x7F) {
        theUTF8String[0] = (char)theUCS2Char;
        return 1;
    }
    if (theUCS2Char <= 0x7FF) {
        theUTF8String[0] = (char)(UTF8_TWO_BYTE_TAG | (theUCS2Char >> 6));
        theUTF8String[1] = (char)(UTF8_FOLLOW_BYTE_TAG | (theUCS2Char & UTF8_FOLLOW_BYTE_MASK));
        return 2;
    }
    theUTF8String[0] = (char)(UTF8_THREE_BYTE_TAG | (theUCS2Char >> 12));
    theUTF8String[1] = (char)(UTF8_FOLLOW_BYTE_TAG | ((theUCS2Char >> 6) & UTF8_FOLLOW_BYTE_MASK));
    theUTF8String[2] = (char)(UTF8_FOLLOW_BYTE_TAG | (theUCS2Char & UTF8_FOLLOW_BYTE_MASK));
    return 3;
}

// gsXmlCreateStreamWriter
GSXmlStreamWriter fn_80362578(const char** namespaces, int count) {
    Buffer* newStream;
    int initialCapacity = 0x400;
    int namespaceLen = 0;
    int i;

    newStream = (Buffer*)gsimalloc(sizeof(Buffer));
    if (newStream == NULL)
        return NULL;

    for (i = 0; i < 4; i++)
    {
        namespaceLen += strlen("xmlns:") + 1;
        namespaceLen += strlen(GS_XML_SOAP_DEFAULT_NAMESPACES[i]);
    }
    for (i = 0; i < count; i++)
    {
        namespaceLen += strlen("xmlns:") + 1;
        namespaceLen += strlen(namespaces[i]);
    }

    while (initialCapacity < namespaceLen)
        initialCapacity += 0x400;

    newStream->data = (char*)gsimalloc(initialCapacity);
    if (newStream->data == NULL)
        return NULL;
    newStream->capacity = initialCapacity;
    newStream->length = 0;
    newStream->data[0] = 0;
    newStream->changed = 0;

    if (!append(newStream, "<?xml version=\"1.0\" encoding=\"UTF-8\"?><SOAP-ENV:Envelope")) {
        gsifree(newStream->data);
        gsifree(newStream);
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        if (!append_char(newStream, ' ') || !append(newStream, "xmlns:") || !append(newStream, GS_XML_SOAP_DEFAULT_NAMESPACES[i])) {
            gsifree(newStream->data);
            gsifree(newStream);
            return NULL;
        }
    }
    for (i = 0; i < count; i++) {
        if (!append_char(newStream, ' ') || !append(newStream, "xmlns:") || !append(newStream, namespaces[i])) {
            gsifree(newStream->data);
            gsifree(newStream);
            return NULL;
        }
    }
    if (!append_char(newStream, '>') || !append(newStream, "<SOAP-ENV:Body>")) {
        gsifree(newStream->data);
        gsifree(newStream);
        return NULL;
    }
    return (GSXmlStreamWriter)newStream;
}

// TODO: clean up, give variables real names
GSXmlStreamReader fn_80362C98(void) {
    GSIXmlStreamReader* newStream;

    newStream = gsimalloc(sizeof(GSIXmlStreamReader));
    if (newStream == NULL) {
        return NULL;
    }
    newStream->mElementArray = ArrayNew(0x18, 0x20, fn_80362F4C);
    if (newStream->mElementArray == NULL) {
        gsifree(newStream);
        return NULL;
    }
    newStream->mAttributeArray = ArrayNew(0x18, 0x10, fn_80362F50);
    if (newStream->mAttributeArray == NULL) {
        ArrayFree(newStream->mElementArray);
        gsifree(newStream);
        return NULL;
    }
    newStream->mElemReadIndex = -1;
    newStream->mValueReadIndex = -1;
    return newStream;
}

int gsXmlParseBuffer(GSXmlStreamReader stream, char* data, int len) {
    int readPos = 0;
    GSIXmlStreamReader* reader = stream;
    int length = len;
    char* buffer = data;

    while (readPos < length) {
        if (!fn_80362F64(reader, buffer, length, &readPos, -1)) {
            return 0;
        }
    }
    return 1;
}

void gsXmlFreeWriter(GSXmlStreamWriter stream) {
    GSIXmlStreamWriter* writer = stream;

    gsifree(writer->mBuffer);
    gsifree(writer);
}

void gsXmlFreeReader(GSXmlStreamReader stream) {
    GSIXmlStreamReader* reader = stream;

    ArrayFree(reader->mAttributeArray);
    ArrayFree(reader->mElementArray);
    gsifree(reader);
}

int gsXmlCloseWriter(GSXmlStreamWriter stream) {
    Buffer* writer = stream;

    if (!append(writer, "</SOAP-ENV:Body></SOAP-ENV:Envelope>")) {
        return 0;
    }
    writer->changed = 1;
    return 1;
}

// TODO: clean up, give variables real names
void fn_80362F4C(void* elem) {
}

void fn_80362F50(void* attr) {}

const char* gsXmlWriterGetData(GSXmlStreamWriter stream) {
    GSIXmlStreamWriter* writer = (GSIXmlStreamWriter*)stream;

    return writer->mBuffer;
}

int gsXmlWriterGetDataLength(GSXmlStreamWriter stream) {
    GSIXmlStreamWriter* writer = (GSIXmlStreamWriter*)stream;

    return writer->mLen;
}

// gsiXmlUtilParseElement
int fn_80362F64(GSIXmlStreamReader* reader, char* buffer, int len, int* pos, int parentIndex) {
    GSIXmlElement newElem;
    GSIXmlAttribute newAttr;
    int startPos;
    int storeElement = 1;

    gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos);
    if (*pos >= len)
        return 1;

    memset(&newElem, 0, sizeof(newElem));

    if (buffer[*pos] != '<')
        return 0;
    (*pos)++;
    if (*pos >= len)
        return 0;
    if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
        return 0;

    if (buffer[*pos] == '!' || buffer[*pos] == '?' || buffer[*pos] == '%' || buffer[*pos] == '/') {
        storeElement = 0;
        (*pos)++;
        startPos = *pos - 2;
    } else {
        startPos = *pos - 1;
    }

    if (!fn_80363840(reader, buffer, len, pos, (GSIXmlString*)&newElem.mName))
        return 0;
    if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
        return 0;

    if (storeElement) {
        newElem.mAttributeIndex = ArrayLength(reader->mElementArray);
        newElem.mParentIndex = parentIndex;
        ArrayAppend(reader->mElementArray, &newElem);
    }

    while (*pos < len && xml_isalnum(buffer[*pos])) {
        memset(&newAttr, 0, sizeof(newAttr));
        if (!fn_80363840(reader, buffer, len, pos, &newAttr.mName))
            return 0;
        if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
            return 0;
        if (buffer[*pos] != '=')
            return 0;
        (*pos)++;
        if (!fn_80363A6C(reader, buffer, len, pos, &newAttr.mValue))
            return 0;
        if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
            return 0;
        if (storeElement) {
            newAttr.mIndex = ArrayLength(reader->mAttributeArray);
            newAttr.mParentIndex = newElem.mAttributeIndex;
            ArrayAppend(reader->mAttributeArray, &newAttr);
        }
    }

    if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
        return 0;

    if ((!xml_isalnum(buffer[startPos + 1]) && buffer[*pos] == buffer[startPos + 1]) || buffer[*pos] == '/') {
        (*pos)++;
        if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
            return 0;
        if (buffer[*pos] != '>')
            return 0;
        (*pos)++;
        return 1;
    }

    if (buffer[*pos] != '>')
        return 0;
    (*pos)++;
    if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
        return 0;

    if (buffer[*pos] != '<') {
        if (!gsiXmlUtilParseValue(reader, buffer, len, pos, (GSIXmlString*)&newElem.mValue))
            return 0;
        if (storeElement)
            ArrayReplaceAt(reader->mElementArray, &newElem, newElem.mAttributeIndex);
        if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
            return 0;
    }

    while (*pos < len) {
        int childPos = *pos;
        if (buffer[*pos] != '<')
            return 0;
        (*pos)++;
        if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
            return 0;
        if (buffer[*pos] == '/') {
            (*pos)++;
            if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
                return 0;
            if (*pos + newElem.mNameLen >= len)
                return 0;
            if (strncmp((const char*)newElem.mName, &buffer[*pos], newElem.mNameLen) != 0)
                return 0;
            *pos += newElem.mNameLen;
            if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
                return 0;
            if (buffer[*pos] != '>')
                return 0;
            (*pos)++;
            return 1;
        }
        if (newElem.mValue != NULL)
            return 0;
        *pos = childPos;
        if (!fn_80362F64(reader, buffer, len, pos, newElem.mAttributeIndex))
            return 0;
        gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos);
    }
    return 0;
}

// gsiXmlUtilParseName
int fn_80363840(GSIXmlStreamReader* reader, char* buffer, int len, int* pos, GSIXmlString* strOut) {
    int colonFound = 0;
    char ch;

    if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
        return 0;
    if (*pos >= len)
        return 0;
    if (!xml_isalnum(buffer[*pos]) || xml_isdigit(buffer[*pos]))
        return 0;

    strOut->mData = (const unsigned char*)&buffer[*pos];
    strOut->mLen = 1;
    (*pos)++;

    while (*pos < len && strchr(" \t\r\n", (ch = buffer[*pos])) == NULL) {
        int c = ch;
        if (c == ':') {
            if (colonFound)
                return 0;
            colonFound = 1;
        } else if (c == '_' || c == '-') {
        } else if (!xml_isalnum(c)) {
            return 1;
        }
        strOut->mLen++;
        (*pos)++;
    }
    return 1;
}

// gsiXmlUtilParseString
int fn_80363A6C(GSIXmlStreamReader* reader, char* buffer, int len, int* pos, GSIXmlString* strOut) {
    char startCh;
    const char* strStart;

    if (!gsiXmlUtilSkipWhiteSpace(reader, buffer, len, pos))
        return 0;

    startCh = buffer[*pos];
    if (startCh != '\"' && startCh != '\'')
        return 0;

    (*pos)++;
    strStart = &buffer[*pos];
    strOut->mLen = 0;
    if (*pos >= len)
        return 0;

    if (buffer[*pos] == startCh) {
        strOut->mData = (const unsigned char*)strStart;
        (*pos)++;
        return 1;
    }

    while (buffer[*pos] != startCh) {
        if (*pos >= len)
            return 0;
        (*pos)++;
        strOut->mLen++;
    }
    (*pos)++;

    if (!fn_80363BDC((char*)strStart, &strOut->mLen))
        return 0;

    strOut->mData = (const unsigned char*)strStart;
    return 1;
}

// TODO: clean up, give variables real names
int fn_80363BDC(char *buf, int *len)
{
    int i = 0;
    int n;
    char *semi;
    unsigned int sp8;
    signed char c;
    int val;
    int j;

    while (i < *len) {
        if (get_char(buf, i) != '&') {
            i++;
            continue;
        }

        if (strncmp(buf + i, "&amp;", 5) == 0) {
            buf[i++] = '&';
            n = 4;
        } else if (strncmp(buf + i, "&quot;", 6) == 0) {
            buf[i++] = '"';
            n = 5;
        } else if (strncmp(buf + i, "&apos;", 6) == 0) {
            buf[i++] = 0x27;
            n = 5;
        } else if (strncmp(buf + i, "&lt;", 4) == 0) {
            buf[i++] = '<';
            n = 3;
        } else if (strncmp(buf + i, "&gt;", 4) == 0) {
            buf[i++] = '>';
            n = 3;
        } else if (strncmp(buf + i, "&#x", 3) == 0) {
            int flag;
            unsigned int mask;

            sp8 = 0;
            flag = 0;
            mask = 0xff000000;
            semi = strchr(buf + (i + 3), ';');
            if (semi == 0)
                return 0;
            if (semi - (buf + (i + 3)) > 8)
                return 0;

            sscanf(buf + (i + 3), "%08x", &sp8);
            for (j = 0; j < 4; j++) {
                c = (signed char)((sp8 & mask) >> ((3 - j) * 8));
                if (flag != 0 || c != 0) {
                    buf[i++] = c;
                    flag = 1;
                }
                mask >>= 8;
            }
            n = (semi - (buf + i)) + 1;
        } else if (strncmp(buf + i, "&#", 2) == 0) {
            int flag;
            unsigned int mask;

            flag = 0;
            mask = 0xff000000;
            semi = strchr(buf + (i + 2), ';');
            if (semi == 0)
                return 0;

            val = atoi(buf + (i + 2));
            for (j = 0; j < 4; j++) {
                c = (signed char)((val & mask) >> ((3 - j) * 8));
                if (flag != 0 || c != 0) {
                    buf[i++] = c;
                    flag = 1;
                }
                mask >>= 8;
            }
            n = (semi - (buf + i)) + 1;
        } else {
            return 0;
        }

        memmove(buf + i, buf + (i + n), *len - (i + n));
        memset(buf + (*len - n), 0x20, n);
        *len -= n;
    }

    return 1;
}

int gsXmlWriteOpenTag(GSXmlStreamWriter stream, const char* ns, const char* tag) {
    Buffer* writer = stream;

    if (!append_char(writer, '<') || !append(writer, ns) || !append_char(writer, ':') || !append(writer, tag) || !append_char(writer, '>')) {
        return 0;
    }
    return 1;
}

int gsXmlWriteCloseTag(GSXmlStreamWriter stream, const char* ns, const char* tag) {
    Buffer* writer = stream;

    if (!append_char(writer, '<') || !append_char(writer, '/') || !append(writer, ns) || !append_char(writer, ':') || !append(writer, tag) || !append_char(writer, '>')) {
        return 0;
    }
    return 1;
}

// gsXmlWriteStringElement
int fn_803646CC(GSXmlStreamWriter stream, const char* ns, const char* tag, const char* value) {
    int len = strlen(value);
    int i;
    Buffer* writer = (Buffer*)stream;

    for (i = 0; i < len; i++) {
        unsigned char c = ((const unsigned char*)value)[i];
        if (c < 0x20 && c != 0x09 && c != 0x0A && c != 0x0D)
            return 0;
    }

    if (!open_tag(writer, ns, tag) || !fn_80367280(writer, value) || !close_tag(writer, ns, tag))
        return 0;
    return 1;
}

// gsXmlWriteUnicodeStringElement
int fn_80364DAC(GSXmlStreamWriter stream, const char* ns, const char* tag, const unsigned short* value) {
    int len = xml_ucs2len(value);
    int i;
    Buffer* writer = (Buffer*)stream;

    for (i = 0; i < len; i++) {
        unsigned short c = value[i];
        if (c < 0x20) {
            if (c != 0x09 && c != 0x0A && c != 0x0D)
                return 0;
        } else if (c > 0xD7FF && c < 0xE000) {
            return 0;
        } else if (c > 0xFFFD) {
            return 0;
        }
    }

    if (!open_tag(writer, ns, tag) || !gsiXmlUtilWriteUnicodeString(writer, value) || !close_tag(writer, ns, tag))
        return 0;
    return 1;
}

// gsXmlWriteIntElement
int fn_80365548(GSXmlStreamWriter stream, const char *a, const char *b, int value)
{
    Buffer *self = (Buffer*)stream;
    char text[32];
    sprintf(text, "%d", value);
    if (!open_tag(self, a, b) || !append(self, text) || !close_tag(self, a, b)) return 0;
    return 1;
}

// TODO: clean up, give variables real names
int fn_80365C7C(Buffer *self, const char *a, const char *b, double value)
{
    char text[32];
    sprintf(text, "%f", value);
    if (!open_tag(self, a, b) || !append(self, text) || !close_tag(self, a, b)) return 0;
    return 1;
}

// gsXmlWriteBase64BinaryElement
int fn_803663AC(GSXmlStreamWriter stream, const char *a, const char *b, const unsigned char *data, int len)
{
    Buffer *self = (Buffer*)stream;
    B64StreamData streamData;
    char chunk[5];

    if (!open_tag(self, a, b)) return 0;
    B64InitEncodeStream(&streamData, (int)data, len, 0);
    while (B64EncodeStream(&streamData, chunk)) {
        chunk[4] = '\0';
        if (!append(self, chunk)) return 0;
    }
    if (!close_tag(self, a, b)) return 0;
    return 1;
}

// gsXmlWriteDateTimeElement
int fn_80366B18(GSXmlStreamWriter stream, const char *a, const char *b, long long value)
{
    Buffer *self = (Buffer*)stream;
    char text[21];
    XmlDate* date = gsiSecondsToDate(&value);
    sprintf(text, "%d-%02d-%02dT%02d:%02d:%02dZ", date->tm_year + 1900, date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min, date->tm_sec);
    if (!open_tag(self, a, b) || !append(self, text) || !close_tag(self, a, b)) return 0;
    return 1;
}

// gsiXmlUtilWriteXmlSafeString
int fn_80367280(Buffer* self, const char* str) {
    int len = strlen(str);
    int i;
    int ok;

    for (i = 0; i < len; i++, str++) {
        if (*str == '&') {
            ok = append(self, "&amp;");
        } else if (*str == '\'') {
            ok = append(self, "&apos;");
        } else if (*str == '"') {
            ok = append(self, "&quot;");
        } else if (*str == '<') {
            ok = append(self, "&lt;");
        } else if (*str == '>') {
            ok = append(self, "&gt;");
        } else if (*str == ' ') {
            ok = append(self, "&#x20;");
        } else if (*str < 0x20 || (unsigned char)*str > 0x7F) {
            char numbuf[8];
            sprintf(numbuf, "&#x%02x;", (unsigned char)*str);
            numbuf[6] = '\0';
            ok = append(self, numbuf);
        } else {
            ok = append_char(self, *str);
        }
        if (!ok)
            return 0;
    }
    return 1;
}

int gsXmlMoveToStart(GSXmlStreamReader stream) {
    GSIXmlStreamReader* reader = stream;

    reader->mElemReadIndex = -1;
    reader->mValueReadIndex = -1;
    return 1;
}

int gsXmlMoveToNext(GSXmlStreamReader stream, const char* matchtag) {
    GSIXmlStreamReader* reader = stream;
    int i;

    for (i = reader->mElemReadIndex + 1; i < ArrayLength(reader->mElementArray); i++) {
        if (gsiXmlUtilTagMatches(matchtag, ArrayNth(reader->mElementArray, i))) {
            reader->mElemReadIndex = i;
            reader->mValueReadIndex = -1;
            return 1;
        }
    }
    return 0;
}

int gsXmlReadChildAsString(GSXmlStreamReader stream, const char* matchtag, const char** valueOut, int* lenOut) {
    GSIXmlStreamReader* reader = stream;
    GSIXmlElement* elem;
    int i;

    if (reader->mValueReadIndex == -1) {
        reader->mValueReadIndex = reader->mElemReadIndex;
    }
    for (i = reader->mValueReadIndex + 1; i < ArrayLength(reader->mElementArray); i++) {
        elem = ArrayNth(reader->mElementArray, i);
        if (elem->mParentIndex == reader->mElemReadIndex && gsiXmlUtilTagMatches(matchtag, elem)) {
            reader->mValueReadIndex = i;
            *valueOut = elem->mValue;
            *lenOut = elem->mValueLen;
            return 1;
        } else if (elem->mParentIndex < reader->mElemReadIndex) {
            return 0;
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
int fn_803679BC(GSXmlStreamReader stream, const char* matchtag, char* valueOut, int maxLen) {
    const char* strValue = NULL;
    int strLen = 0;

    if (!gsXmlReadChildAsString(stream, matchtag, &strValue, &strLen)) {
        valueOut[0] = '\0';
        return 0;
    }
    strncpy(valueOut, strValue, maxLen < strLen ? maxLen : strLen);
    valueOut[maxLen - 1 < strLen ? maxLen - 1 : strLen] = '\0';
    return 1;
}

int gsXmlReadChildAsInt(GSXmlStreamReader stream, const char* matchtag, int* valueOut) {
    GSIXmlStreamReader* reader = stream;
    GSIXmlElement* elem;
    int i;

    if (reader->mValueReadIndex == -1) {
        reader->mValueReadIndex = reader->mElemReadIndex;
    }
    for (i = reader->mValueReadIndex + 1; i < ArrayLength(reader->mElementArray); i++) {
        elem = ArrayNth(reader->mElementArray, i);
        if (elem->mParentIndex == reader->mElemReadIndex && gsiXmlUtilTagMatches(matchtag, elem)) {
            reader->mValueReadIndex = i;
            if (elem->mValue == NULL) {
                return 0;
            }
            *valueOut = atoi(elem->mValue);
            return 1;
        } else if (elem->mParentIndex < reader->mElemReadIndex) {
            return 0;
        }
    }
    return 0;
}

// gsXmlReadChildAsDateTimeElement. Nothing in the game calls it, so the linker strips its code; only its format
// string survives at the end of this unit's .data.
// HYPOTHESIS: body follows the GameSpy SDK reader functions above (search the children, then parse the value).
int gsXmlReadChildAsDateTimeElement(GSXmlStreamReader stream, const char* matchtag, long long* valueOut) {
    GSIXmlStreamReader* reader = stream;
    GSIXmlElement* elem;
    XmlDate date;
    int i;

    if (reader->mValueReadIndex == -1) {
        reader->mValueReadIndex = reader->mElemReadIndex;
    }
    for (i = reader->mValueReadIndex + 1; i < ArrayLength(reader->mElementArray); i++) {
        elem = ArrayNth(reader->mElementArray, i);
        if (elem->mParentIndex == reader->mElemReadIndex && gsiXmlUtilTagMatches(matchtag, elem)) {
            reader->mValueReadIndex = i;
            if (elem->mValue == NULL) {
                return 0;
            }
            sscanf(elem->mValue, "%i-%02d-%02dT%02d:%02d:%02d", &date.tm_year, &date.tm_mon, &date.tm_mday,
                   &date.tm_hour, &date.tm_min, &date.tm_sec);
            date.tm_year -= 1900;
            date.tm_mon -= 1;
            *valueOut = gsiDateToSeconds(&date);
            return 1;
        } else if (elem->mParentIndex < reader->mElemReadIndex) {
            return 0;
        }
    }
    return 0;
}

int gsiXmlUtilTagMatches(const char* matchtag, void* element) {
    GSIXmlElement* elem = element;
    int nsOffset = 0;
    const char* tag;

    if (matchtag == NULL) {
        return 1;
    }
    if (matchtag[strlen(matchtag) - 1] == ':') {
        return 0;
    }
    tag = strchr(matchtag, ':');
    if (tag == NULL) {
        tag = matchtag;
    }
    while (nsOffset < elem->mNameLen && elem->mName[nsOffset] != ':') {
        nsOffset++;
    }
    if (nsOffset == elem->mNameLen) {
        nsOffset = 0;
    } else {
        nsOffset++;
    }
    if (strncmp(tag, (const char*)elem->mName + nsOffset, elem->mNameLen - nsOffset) == 0) {
        return 1;
    }
    return 0;
}
