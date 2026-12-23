#include <types.h>
#include <stdio.h>
#include <string.h>
#include <GameSpy/sake/sakeMain.h>

// The request field helpers and the create, update and delete record requests: a translation unit of its own.
// Its .sdata strings start a new block, so its "ns1" literal is a separate copy from the one in sake.c.
// HYPOTHESIS: the file name follows the GameSpy SDK's sakeRequestModify.c; the map gives no file names.

// Function bodies below are derived from https://github.com/jj-link/brawl, where each
// one was matched in a translation unit of its own.
#pragma auto_inline off

// HYPOTHESIS: input layouts follow the GameSpy SDK's create, update and delete record inputs.
typedef struct CreateRecordInput {
    const char* mTableId;
    void* mFields;
    int mNumFields;
} CreateRecordInput;

typedef struct UpdateRecordInput {
    const char* mTableId;
    int mRecordId;
    void* mFields;
    int mNumFields;
} UpdateRecordInput;

typedef struct DeleteRecordInput {
    const char* mTableId;
    int mRecordId;
} DeleteRecordInput;

// TODO: clean up, give variables real names
typedef struct Entry { signed char *name; int type; void *data; int count; } Entry;
struct Inner {
    int first;
    Entry *third;
    int second;
};
struct S {
    char pad[8];
    struct Inner *p;
};


int fn_8038D394(SAKE* sakePtr);
void fn_8038D41C(void* arg);
void sakeSetGame(SAKE sake, const char* gameName, int gameId, const char* secretKey);
void fn_8038D480(SAKE sake, int profileId, const char* loginTicket);
int sakeGetStartRequestResult(SAKE sake);
SAKERequest fn_8038D4D0(SAKE sake, void* input, void* callback, void* userData);
int fn_8038D54C(SAKE sake, int fileId, char* url);
int fn_8038D5D0(SAKE sake, char* url);
int fn_8038D64C(const char* headers, int* result);
int fn_8038D6F8(const char* headers, int* fileId);
SAKERequest fn_8038D77C(SAKE sake, int type, void* input, void* callback, void* userData);
void fn_8038D84C(SAKERequest request);
int fn_8038D850(const char *arg0);
void fn_8038DA60(int httpResult, GSXmlStreamWriter requestData, GSXmlStreamReader response, void* userData);
int fn_8038DC08(SAKERequest request);
int fn_8038DD48(SAKERequest request, SAKEIRequestInfo* info);
int sakeiValidateRequestFields(void *fields, int n);
int sakeiFillSoapRequestFieldValues(SAKERequest request, SAKEField* fields, int numFields);
int fn_8038E1C0(struct S *arg);
int sakeiCreateRecordFillSoapRequest(SAKERequest request);
int fn_8038E268(SAKERequest request);
int fn_8038E2AC(SAKERequest request);
int sakeiUpdateRecordValidateInput(SAKERequest request);
int sakeiUpdateRecordFillSoapRequest(SAKERequest request);
int fn_8038E370(SAKERequest request);
int sakeiDeleteRecordFillSoapRequest(SAKERequest request);

int sakeiValidateRequestFields(void *fields, int n) {
    Entry *p = (Entry *)fields;
    int i;
    for (i = 0; i < n; i++, p++) {
        if (!p->name || !*p->name) return 7;
        if (p->type < 0 || p->type >= 9) return 8;
        if (p->type == 4 && !p->data) return 9;
        if (p->type == 5 && !p->data) return 9;
        if (p->type == 8) {
            if (p->count < 0) return 9;
            if (!p->data && p->count > 0) return 9;
        }
    }
    return 0;
}

// TODO: clean up, give variables real names
int sakeiFillSoapRequestFieldValues(SAKERequest request, SAKEField* fields, int numFields) {
    int i;

    gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "values");
    for (i = 0; i < numFields; fields++, i++) {
        gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "RecordField");
        fn_803646CC(request->mSoapRequest, "ns1", "name", fields->mName);
        gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "value");
        if (fields->mType == 0) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "byteValue");
            fn_80365548(request->mSoapRequest, "ns1", "value", fields->mValue.mByte);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "byteValue");
        } else if (fields->mType == 1) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "shortValue");
            fn_80365548(request->mSoapRequest, "ns1", "value", fields->mValue.mShort);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "shortValue");
        } else if (fields->mType == 2) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "intValue");
            fn_80365548(request->mSoapRequest, "ns1", "value", fields->mValue.mInt);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "intValue");
        } else if (fields->mType == 3) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "floatValue");
            fn_80365C7C(request->mSoapRequest, "ns1", "value", fields->mValue.mFloat);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "floatValue");
        } else if (fields->mType == 4) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "asciiStringValue");
            fn_803646CC(request->mSoapRequest, "ns1", "value", fields->mValue.mAsciiString);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "asciiStringValue");
        } else if (fields->mType == 5) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "unicodeStringValue");
            fn_80364DAC(request->mSoapRequest, "ns1", "value", fields->mValue.mUnicodeString);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "unicodeStringValue");
        } else if (fields->mType == 6) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "booleanValue");
            fn_80365548(request->mSoapRequest, "ns1", "value", fields->mValue.mBoolean != 0);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "booleanValue");
        } else if (fields->mType == 7) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "dateAndTimeValue");
            fn_80366B18(request->mSoapRequest, "ns1", "value", fields->mValue.mDateAndTime);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "dateAndTimeValue");
        } else if (fields->mType == 8) {
            gsXmlWriteOpenTag(request->mSoapRequest, "ns1", "binaryDataValue");
            fn_803663AC(request->mSoapRequest, "ns1", "value", fields->mValue.mBinaryData.mValue, fields->mValue.mBinaryData.mLength);
            gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "binaryDataValue");
        }
        gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "value");
        gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "RecordField");
    }
    return gsXmlWriteCloseTag(request->mSoapRequest, "ns1", "values");
}

// TODO: clean up, give variables real names
int fn_8038E1C0(struct S *arg) {
    struct Inner *p = arg->p;
    int second;
    Entry *third;
    if (p->first == 0) return 4;
    second = p->second;
    if (second < 0) return 6;
    third = p->third;
    if (third == 0 && second > 0) return 5;
    return sakeiValidateRequestFields(third, second);
}

int sakeiCreateRecordFillSoapRequest(SAKERequest request) {
    CreateRecordInput* input = (CreateRecordInput*)request->mInput;

    fn_803646CC(request->mSoapRequest, "ns1", "tableid", input->mTableId);
    sakeiFillSoapRequestFieldValues(request, input->mFields, input->mNumFields);
    return 0;
}

// TODO: clean up, give variables real names
int fn_8038E268(SAKERequest request) {
    int found = gsXmlReadChildAsInt(request->mSoapResponse, "recordid", request->mOutput);
    int result = 0;

    if (found == 0) {
        result = 5;
    }
    return result;
}

// The CreateRecord request: output size, SOAP function, action, response and result tags, then the handlers.
SAKEIRequestInfo lbl_80491104 = {
    4,
    "CreateRecord",
    "SOAPAction: \"http://gamespy.net/sake/CreateRecord\"",
    "CreateRecordResponse",
    "CreateRecordResult",
    (SAKEIValidateInputFunc)fn_8038E1C0,  // still written against its own request view (struct S)
    sakeiCreateRecordFillSoapRequest,
    fn_8038E268,
    NULL,
};

// TODO: clean up, give variables real names
int fn_8038E2AC(SAKERequest request) {
    return fn_8038DD48(request, &lbl_80491104);
}

int sakeiUpdateRecordValidateInput(SAKERequest request) {
    UpdateRecordInput* input = (UpdateRecordInput*)request->mInput;

    if (input->mTableId == NULL) {
        return 4;
    }
    if (input->mNumFields <= 0) {
        return 6;
    }
    if (input->mFields != NULL) {
        return sakeiValidateRequestFields(input->mFields, input->mNumFields);
    }
    return 5;
}

int sakeiUpdateRecordFillSoapRequest(SAKERequest request) {
    UpdateRecordInput* input = (UpdateRecordInput*)request->mInput;

    fn_803646CC(request->mSoapRequest, "ns1", "tableid", input->mTableId);
    fn_80365548(request->mSoapRequest, "ns1", "recordid", input->mRecordId);
    sakeiFillSoapRequestFieldValues(request, input->mFields, input->mNumFields);
    return 0;
}

// TODO: clean up, give variables real names
int fn_8038E370(SAKERequest request) {
    int result = 4;

    if (*(void**)request->mInput != NULL) {
        result = 0;
    }
    return result;
}

int sakeiDeleteRecordFillSoapRequest(SAKERequest request) {
    DeleteRecordInput* input = (DeleteRecordInput*)request->mInput;

    fn_803646CC(request->mSoapRequest, "ns1", "tableid", input->mTableId);
    fn_80365548(request->mSoapRequest, "ns1", "recordid", input->mRecordId);
    return 0;
}
