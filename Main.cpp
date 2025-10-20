#include "plugin.h"

using namespace plugin;

uintptr_t OrigSetCameraZoomLimit = 0;
unsigned int zoomLimit = 0;
unsigned int zoomStep = 0;

class PlayerCamera {
public:
    static void METHOD OnGetCamFocus07(unsigned char *t, DUMMY_ARG, float *out) {
        CallMethod<0x474D70>(t, out); // ReplaySequenceManager::GetCamFocus(COORD3 *)
        if (!*(unsigned int *)(t + 40332)) {
            unsigned int mode = *(unsigned int *)(t + 40288);
            if (mode == 3) { // player head
                unsigned char *player = *(unsigned char **)(t + 40304);
                if (player) {
                    unsigned int playerIndex = *(unsigned int *)(player + 0);
                    unsigned int teamIndex = **(unsigned int **)(player + 20);
                    unsigned char *wvDefs = (unsigned char *)0x9E8F90; // WV_players
                    unsigned char *wv = wvDefs + 0x11D0 * (teamIndex * 11 + playerIndex);
                    float playerVerticalScale = *(float *)(wv + 0x11A0);
                    static char moPose[6528];
                    Call<0x5A8E60>(teamIndex * 11 + playerIndex, moPose, 1); // WV_getPlayerPose(int, float *, int)
                    float offset[3] = { 0.0f, 0.0f, 0.0f };
                    CallMethod<0x705480>(moPose, 5, offset, offset, out, nullptr); // MOPOSE::Bone2World(int, COORD3 *, COORD3 *, COORD3 *, MATRIX4 *)
                    out[0] = out[0] + *(float *)(wv + 0x40);
                    out[1] = out[1] * playerVerticalScale + *(float *)(wv + 0x44);
                    out[2] = out[2] + *(float *)(wv + 0x48);
                }
            }
        }
    }

    static void METHOD OnGetCamFocus08(unsigned char *t, DUMMY_ARG, float *out) {
        CallMethod<0x477D70>(t, out); // ReplaySequenceManager::GetCamFocus(COORD3 *)
        if (!*(unsigned int *)(t + 40332)) {
            unsigned int mode = *(unsigned int *)(t + 40288);
            if (mode == 3) { // player head
                unsigned char *player = *(unsigned char **)(t + 40304);
                if (player) {
                    unsigned int playerIndex = *(unsigned int *)(player + 0);
                    unsigned int teamIndex = **(unsigned int **)(player + 20);
                    unsigned char *wvDefs = (unsigned char *)0xC73300; // WV_players
                    unsigned char *wv = wvDefs + 0x11F0 * (teamIndex * 11 + playerIndex);
                    float playerVerticalScale = *(float *)(wv + 0x11BC);
                    static char moPose[6528];
                    Call<0x5BDCD0>(teamIndex * 11 + playerIndex, moPose, 1); // WV_getPlayerPose(int, float *, int)
                    float offset[3] = { 0.0f, 0.0f, 0.0f };
                    CallMethod<0x731B40>(moPose, 5, offset, offset, playerVerticalScale, out, nullptr); // MOPOSE::Bone2World(int, COORD3 *, COORD3 *, float, COORD3 *, MATRIX4 *)
                    out[0] = out[0] + *(float *)(wv + 0x40);
                    out[1] = out[1] + *(float *)(wv + 0x44);
                    out[2] = out[2] + *(float *)(wv + 0x48);
                }
            }
        }
    }

    static void METHOD OnGetCamFocus10(unsigned char *t, DUMMY_ARG, float *out) {
        CallMethod<0x445A20>(t, out); // ReplaySequenceManager::GetCamFocus(COORD3 *)
        if (!*(unsigned int *)(t + 40336)) {
            unsigned int mode = *(unsigned int *)(t + 40292);
            if (mode == 3) { // player head
                unsigned char *player = *(unsigned char **)(t + 40308);
                if (player) {
                    unsigned int playerIndex = *(unsigned int *)(player + 0);
                    unsigned int teamIndex = **(unsigned int **)(player + 20);
                    unsigned char *wvDefs = (unsigned char *)0x12DE110; // WV_players
                    unsigned char *wv = wvDefs + 0x1220 * (teamIndex * 11 + playerIndex);
                    float playerVerticalScale = *(float *)(wv + 0x11EC);
                    static char moPose[6528];
                    Call<0x5CC1D0>(teamIndex * 11 + playerIndex, moPose, 1); // WV_getPlayerPose(int, float *, int)
                    float offset[3] = { 0.0f, 0.0f, 0.0f };
                    CallMethod<0x7A5070>(moPose, 5, offset, offset, playerVerticalScale, out, nullptr); // MOPOSE::Bone2World(int, COORD3 *, COORD3 *, float, COORD3 *, MATRIX4 *)
                    out[0] = out[0] + *(float *)(wv + 0x40);
                    out[1] = out[1] + *(float *)(wv + 0x44);
                    out[2] = out[2] + *(float *)(wv + 0x48);
                }
            }
        }
    }

    static unsigned char METHOD OnSetCameraZoomLimit(void *t, DUMMY_ARG, unsigned int id, unsigned int value) {
        return CallMethodAndReturnDynGlobal<unsigned char>(OrigSetCameraZoomLimit, t, id, zoomLimit);
    }

    PlayerCamera() {
        if (!CheckPluginName(Magic<'P','l','a','y','e','r','C','a','m','e','r','a','.','a','s','i'>()))
            return;
        auto v = FIFA::GetAppVersion();
        auto settingsFile = FIFA::GameDirPath(L"\\plugins\\PlayerCamera.ini");
        zoomLimit = GetPrivateProfileIntW(L"MAIN", L"ZOOM_LIMIT", 400, settingsFile.c_str()); // original 1450
        zoomStep = GetPrivateProfileIntW(L"MAIN", L"ZOOM_STEP", 20, settingsFile.c_str()); // original 182
        if (v.id() == ID_FIFA07_1100_RLD) {
            patch::SetUInt(0x43F951 + 1, zoomLimit); // in Camera::MoveFreeCamera(int, int, int)
            patch::SetUInt(0x43F962 + 1, zoomLimit); // in Camera::MoveFreeCamera(int, int, int)
            patch::SetUInt(0x4A4EC5 + 1, zoomStep); // in FeReplay::UpdateFreeCam()
            patch::RedirectCall(0x44235A, OnGetCamFocus07); // in CameraPipeline::RunTargetGen(CameraPipeline::TargetType, CamCoord *, int, int)
        }
        else if (v.id() == ID_FIFA08_1200_VTY || v.id() == ID_FIFA08_1200_BFF) {
            patch::SetUInt(0x16652CD + 2, zoomLimit); // in Camera::MoveFreeCamera(int, int, int)
            patch::SetUInt(0x4A95B5 + 1, zoomStep); // in FeReplay::UpdateFreeCam()
            patch::RedirectCall(0x444302, OnGetCamFocus08); // in CameraPipeline::RunTargetGen(CameraPipeline::TargetType, CamCoord *, int, int)
            OrigSetCameraZoomLimit = patch::RedirectJump(0x1665335, OnSetCameraZoomLimit); // CameraPipeline::SetSetting()
        }
        else if (v.id() == ID_FIFA10_1000_RZR) {
            patch::SetUInt(0x1429BE9 + 1, zoomLimit); // in Camera::MoveFreeCamera(int, int, int)
            patch::SetUInt(0x1429BFE + 1, zoomLimit); // in Camera::MoveFreeCamera(int, int, int)
            patch::SetUInt(0x47E7D5 + 1, zoomStep); // in FeReplay::UpdateFreeCam()
            patch::RedirectCall(0x411156, OnGetCamFocus10); // in CameraPipeline::RunTargetGen(CameraPipeline::TargetType, CamCoord *, int, int)
        }
    }
} playerCamera;
