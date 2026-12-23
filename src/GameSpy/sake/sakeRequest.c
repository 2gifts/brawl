#include <types.h>
#include <stdio.h>
#include <string.h>
#include <GameSpy/sake/sakeMain.h>

// The request core (init, free, SOAP callback, start): a translation unit of its own. Its .data strings start
// a new pool after sake.c's, and the code addresses them from that pool's start.
// HYPOTHESIS: the file name follows the GameSpy SDK's sakeRequest.c; the map gives no file names.

char lbl_80536500[SAKE_MAX_URL_LENGTH] = { 0 };

// Function bodies below are derived from https://github.com/jj-link/brawl, where each
// one was matched in a translation unit of its own; they follow the GameSpy SDK's
// sakeRequest.c.
// Checked when sake.c, sakeRequest.c and sakeRequestModify.c were one file: without this pragma 2 functions stopped matching.
#pragma auto_inline off

// TODO: clean up, give variables real names
extern void gsifree(void* arg);

/* jj_8038D850 */
int strcmp(const char *s1, const char *s2);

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
int sakeiCreateRecordFillSoapRequest(SAKERequest request);
int fn_8038E268(SAKERequest request);
int fn_8038E2AC(SAKERequest request);
int sakeiUpdateRecordValidateInput(SAKERequest request);
int sakeiUpdateRecordFillSoapRequest(SAKERequest request);
int fn_8038E370(SAKERequest request);
int sakeiDeleteRecordFillSoapRequest(SAKERequest request);

// TODO: clean up, give variables real names
SAKERequest fn_8038D77C(SAKE sake, int type, void* input, void* callback, void* userData) {
    SAKERequest request;

    sake->mStartRequestResult = 0;
    if (input == NULL) {
        sake->mStartRequestResult = 3;
        return NULL;
    }
    if (sake->mIsGameAuthenticated == 0 || sake->mIsProfileAuthenticated == 0) {
        sake->mStartRequestResult = 1;
        return NULL;
    }
    request = gsimalloc(sizeof(SAKERequestInternal));
    if (request == NULL) {
        sake->mStartRequestResult = 2;
        return NULL;
    }
    memset(request, 0, sizeof(SAKERequestInternal));
    request->mSake = sake;
    request->mType = type;
    request->mInput = input;
    request->mCallback = callback;
    request->mCallbackData = userData;
    return request;
}

// TODO: clean up, give variables real names
void fn_8038D84C(SAKERequest request) {
    gsifree(request);
}

// The SOAP namespace list handed to the XML writer (NULL-terminated).
const char* lbl_8059FBE0[2] = { "ns1=\"http://gamespy.net/sake\"", NULL };

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int fn_8038D850(const char *arg0) {
    int result;
    int comparison;

    if (strcmp(arg0, "Success") == 0) {
        return 0;
    }
    if (strcmp(arg0, "SecretKeyInvalid") == 0) {
        return 1;
    }
    if (strcmp(arg0, "ServiceDisabled") == 0) {
        return 2;
    }
    if (strcmp(arg0, "DatabaseUnavailable") == 0) {
        return 7;
    }
    if (strcmp(arg0, "LoginTicketInvalid") == 0) {
        return 8;
    }
    if (strcmp(arg0, "LoginTicketExpired") == 0) {
        return 9;
    }
    if (strcmp(arg0, "TableNotFound") == 0) {
        return 0xA;
    }
    if (strcmp(arg0, "RecordNotFound") == 0) {
        return 0xB;
    }
    if (strcmp(arg0, "FieldNotFound") == 0) {
        return 0xC;
    }
    if (strcmp(arg0, "FieldTypeInvalid") == 0) {
        return 0xD;
    }
    if (strcmp(arg0, "NoPermission") == 0) {
        return 0xE;
    }
    if (strcmp(arg0, "RecordLimitReached") == 0) {
        return 0xF;
    }
    if (strcmp(arg0, "AlreadyRated") == 0) {
        return 0x10;
    }
    if (strcmp(arg0, "NotRateable") == 0) {
        return 0x11;
    }
    if (strcmp(arg0, "NotOwned") == 0) {
        return 0x12;
    }
    if (strcmp(arg0, "FilterInvalid") == 0) {
        return 0x13;
    }
    comparison = strcmp(arg0, "SortInvalid");
    result = 0x15;
    if (comparison == 0) {
        result = 0x14;
    }
    return result;
}

// sakeiSoapCallback: translates the HTTP result and the result tag of the SOAP response, lets the request callback
// look at the output and frees the request.
// TODO: clean up, give variables real names
void fn_8038DA60(int httpResult, GSXmlStreamWriter requestData, GSXmlStreamReader response, void* userData) {
    SAKERequest request = (SAKERequest)userData;
    void* output = NULL;
    int result;
    char resultStr[0x20];

    if (request == NULL || request->mSake == NULL || request->mInfo == NULL) {
        return;
    }
    switch (httpResult) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 6;
        break;
    default:
        result = 4;
        break;
    }
    if (result == 0) {
        if (!gsXmlMoveToStart(response) || !gsXmlMoveToNext(response, request->mInfo->mResponseTag)
            || !fn_803679BC(response, request->mInfo->mResultTag, resultStr, 0x20)) {
            result = 5;
        } else {
            result = fn_8038D850(resultStr);
            if (result == 0 && request->mInfo->mSakeOutputSize != 0) {
                request->mOutput = gsimalloc(request->mInfo->mSakeOutputSize);
                if (request->mOutput != NULL) {
                    request->mSoapResponse = response;
                    result = request->mInfo->mProcessSoapResponseFunc(request);
                    if (result == 0) {
                        output = request->mOutput;
                    }
                } else {
                    result = 6;
                }
            }
        }
    }
    if (request->mCallback != NULL) {
        ((void (*)(SAKE, SAKERequest, int, void*, void*, void*))request->mCallback)(
            request->mSake, request, result, request->mInput, output, request->mCallbackData);
    }
    if (request->mInfo->mFreeDataFunc != NULL) {
        request->mInfo->mFreeDataFunc(request);
    }
    gsifree(request->mOutput);
    request->mOutput = NULL;
    gsifree(request);
}

// TODO: clean up, give variables real names
int fn_8038DC08(SAKERequest request) {
    SAKEIRequestInfo* info;
    int result;

    info = request->mInfo;
    result = info->mValidateInputFunc(request);
    if (result != 0) {
        return result;
    }
    request->mSoapRequest = fn_80362578(lbl_8059FBE0, 1);
    if (request->mSoapRequest == NULL) {
        return 2;
    }
    gsXmlWriteOpenTag(request->mSoapRequest, "ns1", request->mInfo->mFuncName);
    fn_80365548(request->mSoapRequest, "ns1", "gameid", request->mSake->mGameId);
    fn_803646CC(request->mSoapRequest, "ns1", "secretKey", request->mSake->mSecretKey);
    fn_803646CC(request->mSoapRequest, "ns1", "loginTicket", request->mSake->mLoginTicket);
    result = info->mFillSoapRequestFunc(request);
    if (result != 0) {
        gsXmlFreeWriter(request->mSoapRequest);
        request->mSoapRequest = NULL;
        if (info->mFreeDataFunc) {
            info->mFreeDataFunc(request);
        }
        return result;
    }
    gsXmlWriteCloseTag(request->mSoapRequest, "ns1", request->mInfo->mFuncName);
    gsXmlCloseWriter(request->mSoapRequest);
    return 0;
}

// TODO: clean up, give variables real names
int fn_8038DD48(SAKERequest request, SAKEIRequestInfo* info) {
    int result;

    request->mInfo = info;
    result = fn_8038DC08(request);
    if (result != 0) {
        return result;
    }
    if (lbl_80536500[0] == '\0') {
        snprintf(lbl_80536500, SAKE_MAX_URL_LENGTH, "http://%s.sake.gs.nintendowifi.net/SakeStorageServer/StorageServer.asmx", request->mSake->mGameName);
    }
    fn_803621B8(lbl_80536500, request->mInfo->mSoapAction, request->mSoapRequest, fn_8038DA60, request);
    return 0;
}
