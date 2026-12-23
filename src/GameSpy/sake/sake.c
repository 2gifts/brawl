#include <types.h>
#include <stdio.h>
#include <string.h>
#include <GameSpy/sake/sakeMain.h>


// Function bodies below are derived from https://github.com/jj-link/brawl, where each
// one was matched in a translation unit of its own; they follow the GameSpy SDK's
// sakeMain.c.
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
int fn_8038D394(SAKE* sakePtr) {
    SAKE sake;

    if (__GSIACResult != 1) {
        return 1;
    }
    if (fn_8035E848() != 0) {
        return 2;
    }
    sake = gsimalloc(sizeof(SAKEInternal));
    if (sake == NULL) {
        return 3;
    }
    memset(sake, 0, sizeof(SAKEInternal));
    *sakePtr = sake;
    return 0;
}

void fn_8038D41C(void* arg) {
    gsifree(arg);
}

void sakeSetGame(SAKE sake, const char* gameName, int gameId, const char* secretKey) {
    strcpy(sake->mGameName, gameName);
    strcpy(sake->mSecretKey, secretKey);
    sake->mGameId = gameId;
    sake->mIsGameAuthenticated = 1;
}

// TODO: clean up, give variables real names
void fn_8038D480(SAKE sake, int profileId, const char* loginTicket) {
    sake->mProfileId = profileId;
    memcpy(sake->mLoginTicket, loginTicket, SAKE_LOGIN_TICKET_LENGTH);
    sake->mIsProfileAuthenticated = 1;
}

int sakeGetStartRequestResult(SAKE sake) {
    return sake->mStartRequestResult;
}

// TODO: clean up, give variables real names
SAKERequest fn_8038D4D0(SAKE sake, void* input, void* callback, void* userData) {
    SAKERequest request;
    SAKERequest result;
    int startResult;

    request = fn_8038D77C(sake, 0, input, callback, userData);
    result = request;
    if (request == NULL) {
        result = NULL;
    } else {
        startResult = fn_8038E2AC(request);
        sake->mStartRequestResult = startResult;
        if (startResult != 0) {
            fn_8038D84C(result);
            result = NULL;
        }
    }
    return result;
}

// TODO: clean up, give variables real names
int fn_8038D54C(SAKE sake, int fileId, char* url) {
    if (sake == NULL || url == NULL || !sake->mIsGameAuthenticated || !sake->mIsProfileAuthenticated) {
        return 0;
    }
    return snprintf(url, SAKE_MAX_URL_LENGTH, "http://%s.sake.gamespy.com/SakeFileServer/download.aspx?fileid=%d&gameid=%d&pid=%d", sake->mGameName, fileId, sake->mGameId, sake->mProfileId) >= 0;
}

// TODO: clean up, give variables real names
int fn_8038D5D0(SAKE sake, char* url) {
    if (sake == NULL || url == NULL || !sake->mIsGameAuthenticated || !sake->mIsProfileAuthenticated) {
        return 0;
    }
    return snprintf(url, SAKE_MAX_URL_LENGTH, "http://%s.sake.gamespy.com/SakeFileServer/upload.aspx?gameid=%d&pid=%d", sake->mGameName, sake->mGameId, sake->mProfileId) >= 0;
}

// TODO: clean up, give variables real names
int fn_8038D64C(const char* headers, int* result) {
    const char* headerName = "Sake-File-Result:";
    const char* header = strstr(headers, headerName);
    int value;
    int found;
    int clamped;

    if (header != NULL && sscanf(header + strlen(headerName), " %d", &value) == 1) {
        found = 1;
    } else {
        found = 0;
    }
    if (!found) {
        return 0;
    }
    clamped = value;
    if (clamped >= 6) {
        clamped = 6;
    }
    *result = clamped;
    return 1;
}

// TODO: clean up, give variables real names
int fn_8038D6F8(const char* headers, int* fileId) {
    const char* headerName = "Sake-File-Id:";
    const char* header = strstr(headers, headerName);

    if (header != NULL) {
        if (sscanf(header + strlen(headerName), " %d", fileId) == 1) {
            return 1;
        }
    }
    return 0;
}
