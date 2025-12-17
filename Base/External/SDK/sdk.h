#pragma once
#include <Windows.h>
#include <iostream>

// Math
#include <vector.h>
#include <rotation.h>
#include <Quaternion.h>
#include <fmath.h>
#include <vector2.h>
#include <color.h>

// driver
#include "../../Cheat/Core/Driver/driver.h"
#include "../Log/ts.h"

#include "../../Cheat/Core/Cached/cache.h"


class _CDriver
{
public:
    bool CDriver();
    bool IsDeviceAlive();
};

inline _CDriver* CDriver;

namespace Offsets
{
    inline bool useXbx = true; //idk if we ll keep that its shitty as hell

    static const uintptr_t SteamGWorld = 0x8dc7250;
    static const uintptr_t SteamGNames = 0x8ceb3d8;
    static const uintptr_t SteamGObjects = 0x8cef560 - 0x8;

    static const uintptr_t XbxGWorld = 0x887E4F0;
    static const uintptr_t XbxGNames = 0x87A2628;
    static const uintptr_t XbxGObjects = 0x87A6790 - 0x8;

    static const uintptr_t ComponentToWorld = 0x140;
    static const uintptr_t BoneArray = 0x5C8;
    static const uintptr_t BoneArrayCache = 0x5D8;


    struct UWorld
    {
        static const uintptr_t PersistentLevel = 0x60;
        static const uintptr_t OwningGameInstance = 0x250;
        static const uintptr_t GameState = 0x40;
        static const uintptr_t Level = 0x1a0;
    };

    struct ULevel
    {
        static const uintptr_t Actors = 0xa0;
    };

    struct AActor
    {
        static const uintptr_t RootComponent = 0x160;
        static const uintptr_t Children = 0x150;
        static const uintptr_t CustomTimeDilation = 0x78;
        static const uintptr_t ReplicatedMovement = 0x90;
        static const uintptr_t ActorID = 0x90;
    };

    struct FRepMovement {
        static const uintptr_t LinearVelocity = 0x00;
    };

    struct USceneComponent
    {
        static const uintptr_t WorldLocation = 0x11C;
        static const uintptr_t WorldRotation = 0x104;
        static const uintptr_t Scale3D = 0x110;
        static const uintptr_t AttachParent = 0xd0;
    };

    struct ACharacter
    {
        static const uintptr_t CharacterMovement = 0x420;

    };

    struct UGameInstance
    {
        static const uintptr_t LocalPlayers = 0x38;
    };

    struct UPlayer
    {
        static const uintptr_t PlayerController = 0x30;
    };

    struct APlayerController
    {
        static const uintptr_t AcknowledgedPawn = 0x410;
        static const uintptr_t PlayerCameraManager = 0x430;
        static const uintptr_t ControlRotation = 0x3d0;
        static const uintptr_t NetConnection = 0x5c8;
        static const uintptr_t Character = 0x3b8;
    };

    struct OnlineAthenaPlayerController
    {
        static const uintptr_t IdleDisconnectEnabled = 0x1a71;
    };

    struct APawn
    {
        static const uintptr_t PlayerState = 0x3C0;
        static const uintptr_t ControlInputVector = 0x3f8;
    };

    struct APlayerState
    {
        static const uintptr_t PlayerName = 0x3A8;
        static const uintptr_t PlayerId = 0x3c8;
    };

    struct AAthenaCharacter
    {
        static const uintptr_t AthenaCharacterMovementComponent = 0x708;
        static const uintptr_t WieldedItemComponent = 0x870;
        static const uintptr_t HealthComponent = 0x8A0;
        static const uintptr_t ActionStateCreatorDefinition = 0x7c0;
    };

    struct UHealthComponent
    {
        static const uintptr_t MaxHealth = 0xD0;
        static const uintptr_t CurrentHealthInfo = 0xD4;
    };

    struct FCurrentHealthInfo
    {
        static const uintptr_t Health = 0x0;
    };

    struct AAthenaPlayerCharacter
    {
        static const uintptr_t CameraFOVWhenSprinting = 0xF50;
    };

    struct UWieldedItemComponent
    {
        static const uintptr_t CurrentlyWieldedItem = 0x2E0;
    };

    struct AProjectileWeapon
    {
        static const uintptr_t WeaponParameters = 0x848;
    };

    struct WeaponParameters
    {
        static const uintptr_t InAimFOV = 0x198;
        static const uintptr_t EquipDuration = 0xC;
        static const uintptr_t IntoAimingDuration = 0x10;
        static const uintptr_t RecoilDuration = 0x14;
        static const uintptr_t ReloadDuration = 0x18;
        static const uintptr_t InaccuracySeed = 0x54;
        static const uintptr_t ProjectileDistributionMaxAngle = 0x58;
        static const uintptr_t SecondsUntilZoomStarts = 0x178;
        static const uintptr_t AmmoParams = 0x80;
        static const uintptr_t HipFireProjectileShotParams = 0x1C;
        static const uintptr_t AimDownSightsProjectileShotParams = 0x38;
        static const uintptr_t NumberOfProjectiles = 0x4c;
    };

    struct FProjectileShotParams
    {
        static constexpr uintptr_t InaccuracySeedFProjectileShotParams = 0x00;
        static constexpr uintptr_t ProjectileDistributionMaxAngleFProjectileShotParams = 0x04;
        static constexpr uintptr_t NumberOfProjectiles = 0x08;

    };

    struct AthenaGameState
    {
        static const uintptr_t ProjectileCooldownService = 0x810;
        static const uintptr_t IslandService = 0x5e8;
        static constexpr uintptr_t CrewService = 0x5d0;
        static constexpr uintptr_t ShipService = 0x590;
    };

    struct IslandService
    {
        static const uintptr_t IslandArray = 0x458;
        static const uintptr_t IslandDataAsset = 0x488;
    };

    struct UIslandDataAsset {
        static const uintptr_t IslandDataEntries = 0x48;
    };;

    struct UIslandDataAssetEntry {
        static const uintptr_t IslandName = 0x28;
    };;;

    struct Island {
        static const uintptr_t IslandName = 0x0;
        static const uintptr_t IslandBoundsCentre = 0x28;
    };;

    struct ProjectileCooldownServiceSettings
    {
        static const uintptr_t ProjectileCooldownTime = 0x38;
    };

    struct ProjectileCooldownService
    {
        static const uintptr_t ProjectileCooldownServiceSettings = 0x3c8;
    };

    struct APlayerCameraManager
    {
        static const uintptr_t CameraCache = 0x410;
        static const uintptr_t DefaultFOV = 0x3b8;
    };


    struct HumanoidActionStateCreatorDefinition
    {
        static const uintptr_t LeaveGhostShipParams = 0x920;
        static const uintptr_t DeadParams = 0x870;
    };

    struct DeadActionStateParams
    {
        static const uintptr_t FadeColour = 0x10;
        static const uintptr_t DeathCameraBlackFadeColour = 0x34;
    };

    struct LeaveGhostShipActionStateParams
    {
        static const uintptr_t FadeColour = 0x10;
    };

    struct LinearColor
    {
        static const uintptr_t R = 0x0;
        static const uintptr_t G = 0x4;
        static const uintptr_t B = 0x8;
        static const uintptr_t A = 0xc;
    };

    struct UCharacterMovementComponent {
        static const uintptr_t NetMoveDelta = 0x260;
        static const uintptr_t MovementMode = 0x188;
        static const uintptr_t Velocity = 0xdc;
    };



    struct UAthenaCharacterMovementComponent {
        static const uintptr_t SwimParams = 0x590;
    };;

    struct FAthenaCharacterSwimParams {
        static const uintptr_t EnterSwimmingDepth = 0x00;
        static const uintptr_t ExitSwimmingDepth = 0x04;
    };

    struct ALightingController
    {
        static constexpr uintptr_t FixedTimeOfDay = 0x6f8;
        static constexpr uintptr_t IsFixedTimeOfDay = 0x700;
        static constexpr uintptr_t Fog = 0x778;
        static constexpr uintptr_t UnderwaterFog = 0x780;
        static constexpr uintptr_t SkyLight = 0x7a0;
        static constexpr uintptr_t RainParams = 0x548;
        static constexpr uintptr_t SkyDome = 0x768;
        static constexpr uintptr_t LightingSettings = 0x6d8;

    };

    struct UExponentialHeightFogComponent {
        static constexpr uintptr_t FogDensity = 0x2d0;
        static constexpr uintptr_t FogHeightFalloff = 0x314;
        static constexpr uintptr_t FogMaxOpacity = 0x318;
        static constexpr uintptr_t StartDistance = 0x31c;
        static constexpr uintptr_t FarDistance = 0x320;
    };;

    struct ULightingControllerSettings
    {

        static constexpr uintptr_t FogUnderwaterMaxOpacityStatic = 0x308;
        static constexpr uintptr_t FogUnderwaterScatterExpStatic = 0x30C;
        static constexpr uintptr_t FogUnderwaterStartDistanceStatic = 0x310;
        static constexpr uintptr_t FogUnderwaterBrightnessNearStatic = 0x314;
        static constexpr uintptr_t FogUnderwaterBrightnessFarStatic = 0x318;
        static constexpr uintptr_t FogDirectionalInscatteringStartStatic = 0x31C;
        static constexpr uintptr_t FogUnderwaterDirectionalInscatteringStartStatic = 0x320;
        static constexpr uintptr_t UnderwaterDirectionalLightMinBrightnessStatic = 0x324;

        static constexpr uintptr_t CloudRimlightScaleCurve = 0x128;
        static constexpr uintptr_t CloudSkylightScaleCurve = 0x130;
        static constexpr uintptr_t CloudSunlightScaleCurve = 0x138;
        static constexpr uintptr_t CloudGlobalPressureCurve = 0x140;
        static constexpr uintptr_t VfxCloudBrightnessCurve = 0x150;
        static constexpr uintptr_t CloudBottomBrightnessCurve = 0x160;
        static constexpr uintptr_t CloudSunlightShadowingCurve = 0x168;
        static constexpr uintptr_t CloudShadowBrightnessCurve = 0x188;
        static constexpr uintptr_t StormCloudShadowBrightnessCurve = 0x190;
        static constexpr uintptr_t StormPostBloomIntensityCurve = 0x198;
        static constexpr uintptr_t StormPostBloomThresholdCurve = 0x1a0;

        static constexpr uintptr_t CloudRimlightColourCurve = 0x240;
        static constexpr uintptr_t CloudSkylightColourCurve = 0x248;
        static constexpr uintptr_t CloudSunlightColourCurve = 0x250;
        static constexpr uintptr_t StormRainColourCurve = 0x290;
        static constexpr uintptr_t StormSkyLightColourCurve = 0x298;
        static constexpr uintptr_t StormPostGammaCurve = 0x2a0;
        static constexpr uintptr_t StormFogColourUnderwaterCurve = 0x2a8;
        static constexpr uintptr_t StormFogColourAwayUnderwaterCurve = 0x2b0;
        static constexpr uintptr_t StormWaterColourCurve = 0x2b8;
        static constexpr uintptr_t StormWaterColourShallowCurve = 0x2c0;
        static constexpr uintptr_t StormWaterBackLitColourCurve = 0x2c8;
        static constexpr uintptr_t StormWaterFoamColourCurve = 0x2d0;
        static constexpr uintptr_t StormWaterFoamHighlightColourCurve = 0x2d8;
        static constexpr uintptr_t StormWaterAmbientColourCurve = 0x2e0;
        static constexpr uintptr_t StormPostReflectionProbeTintCurve = 0x2e8;
    };

    struct ACrewService
    {
        static constexpr uintptr_t Crews = 0x478;
    };

    struct FCrews
    {
        static constexpr uintptr_t CrewId = 0x00;
        static constexpr uintptr_t Players = 0x20;
        static constexpr uintptr_t CrewSessionTemplate = 0x30;
    };
}

namespace Enums
{
    enum EMovementMode
    {
        MOVE_None = 0,  // Aucun mouvement
        MOVE_Walking = 1,  // Marche/Course
        MOVE_NavWalking = 2,  // Navigation walking
        MOVE_Falling = 3,  // Chute/En l'air
        MOVE_Swimming = 4,  // Nage
        MOVE_Flying = 5,  // Vol
        MOVE_Custom = 6,  // Mode personnalis�
        MOVE_MAX = 7   // Nombre total de modes
    };
}

struct FQuat
{
    float x;
    float y;
    float z;
    float w;
};



struct FTransform
{
    FQuat   Rotation;    // 16 bytes
    Vector3 Translation; // 12 bytes
    float   pad0;        // 4 bytes (alignment)
    Vector3 Scale3D;     // 12 bytes
    float   pad1;        // 4 bytes (alignment)

    D3DMATRIX ToMatrixWithScale()
    {
        D3DMATRIX m;

        const float x2 = Rotation.x + Rotation.x;
        const float y2 = Rotation.y + Rotation.y;
        const float z2 = Rotation.z + Rotation.z;

        const float xx2 = Rotation.x * x2;
        const float yy2 = Rotation.y * y2;
        const float zz2 = Rotation.z * z2;

        const float xy2 = Rotation.x * y2;
        const float xz2 = Rotation.x * z2;
        const float yz2 = Rotation.y * z2;

        const float wx2 = Rotation.w * x2;
        const float wy2 = Rotation.w * y2;
        const float wz2 = Rotation.w * z2;

        m._11 = (1.0f - (yy2 + zz2)) * Scale3D.x;
        m._12 = (xy2 + wz2) * Scale3D.x;
        m._13 = (xz2 - wy2) * Scale3D.x;
        m._14 = 0.0f;

        m._21 = (xy2 - wz2) * Scale3D.y;
        m._22 = (1.0f - (xx2 + zz2)) * Scale3D.y;
        m._23 = (yz2 + wx2) * Scale3D.y;
        m._24 = 0.0f;

        m._31 = (xz2 + wy2) * Scale3D.z;
        m._32 = (yz2 - wx2) * Scale3D.z;
        m._33 = (1.0f - (xx2 + yy2)) * Scale3D.z;
        m._34 = 0.0f;

        m._41 = Translation.x;
        m._42 = Translation.y;
        m._43 = Translation.z;
        m._44 = 1.0f;

        return m;
    }
};




inline D3DMATRIX MatrixMultiplication(D3DMATRIX pM1, D3DMATRIX pM2)
{
    D3DMATRIX pOut;
    pOut._11 = pM1._11 * pM2._11 + pM1._12 * pM2._21 + pM1._13 * pM2._31 + pM1._14 * pM2._41;
    pOut._12 = pM1._11 * pM2._12 + pM1._12 * pM2._22 + pM1._13 * pM2._32 + pM1._14 * pM2._42;
    pOut._13 = pM1._11 * pM2._13 + pM1._12 * pM2._23 + pM1._13 * pM2._33 + pM1._14 * pM2._43;
    pOut._14 = pM1._11 * pM2._14 + pM1._12 * pM2._24 + pM1._13 * pM2._34 + pM1._14 * pM2._44;
    pOut._21 = pM1._21 * pM2._11 + pM1._22 * pM2._21 + pM1._23 * pM2._31 + pM1._24 * pM2._41;
    pOut._22 = pM1._21 * pM2._12 + pM1._22 * pM2._22 + pM1._23 * pM2._32 + pM1._24 * pM2._42;
    pOut._23 = pM1._21 * pM2._13 + pM1._22 * pM2._23 + pM1._23 * pM2._33 + pM1._24 * pM2._43;
    pOut._24 = pM1._21 * pM2._14 + pM1._22 * pM2._24 + pM1._23 * pM2._34 + pM1._24 * pM2._44;
    pOut._31 = pM1._31 * pM2._11 + pM1._32 * pM2._21 + pM1._33 * pM2._31 + pM1._34 * pM2._41;
    pOut._32 = pM1._31 * pM2._12 + pM1._32 * pM2._22 + pM1._33 * pM2._32 + pM1._34 * pM2._42;
    pOut._33 = pM1._31 * pM2._13 + pM1._32 * pM2._23 + pM1._33 * pM2._33 + pM1._34 * pM2._43;
    pOut._34 = pM1._31 * pM2._14 + pM1._32 * pM2._24 + pM1._33 * pM2._34 + pM1._34 * pM2._44;
    pOut._41 = pM1._41 * pM2._11 + pM1._42 * pM2._21 + pM1._43 * pM2._31 + pM1._44 * pM2._41;
    pOut._42 = pM1._41 * pM2._12 + pM1._42 * pM2._22 + pM1._43 * pM2._32 + pM1._44 * pM2._42;
    pOut._43 = pM1._41 * pM2._13 + pM1._42 * pM2._23 + pM1._43 * pM2._33 + pM1._44 * pM2._43;
    pOut._44 = pM1._41 * pM2._14 + pM1._42 * pM2._24 + pM1._43 * pM2._34 + pM1._44 * pM2._44;

    return pOut;
}

template<class T>
class TArray
{
public:
    int Length() const
    {
        return m_nCount;
    }

    bool IsValid() const
    {
        if (m_nCount > m_nMax)
            return false;
        if (!m_Data)
            return false;
        return true;
    }

    uint64_t GetAddress() const
    {
        return m_Data;
    }

    T GetById(int i)
    {
        return read<T>(m_Data + i * sizeof(T));
    }

protected:
    uint64_t m_Data;
    uint32_t m_nCount;
    uint32_t m_nMax;
};



#define MAX_STRING_LENGTH 64
struct FString : private TArray<wchar_t>
{
    std::wstring ToWString() const
    {
        if (!IsValid() || m_nCount <= 0)
            return L"";

        wchar_t* buffer = new wchar_t[m_nCount + 1];
        memset(buffer, 0, (m_nCount + 1) * sizeof(wchar_t));

        driver::read_physical_memory((PVOID)m_Data, buffer, m_nCount * sizeof(wchar_t));

        std::wstring result(buffer);
        delete[] buffer;
        return result;
    }

    std::string ToString() const
    {
        std::wstring ws = ToWString();

        int size_needed = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), NULL, 0, NULL, NULL);
        std::string str(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), (int)ws.size(), &str[0], size_needed, NULL, NULL);

        return str;
    }
};







struct FMinimalViewInfo
{
    Vector3 Location; // 0x0(0x0)
    Vector3 Rotation; // 0xC(0xC)

    char pad_4[0x10];
    float FOV; // 0x18(0x18)

    float DesiredFOV; // 0x1c(0x04)
    float OrthoWidth; // 0x20(0x04)
    float OrthoNearClipPlane; // 0x24(0x04)
    float OrthoFarClipPlane; // 0x28(0x04)
    float AspectRatio; // 0x2c(0x04)
};


struct FCameraCacheEntry
{
    float Timestamp; // 0x00(0x04)
    char pad_4[0x10 - 0x04]; // 0x04(0x0c)
    FMinimalViewInfo POV; // 0x10(0x10)
};


namespace OutSDK
{
    class UPatternScan
    {
    public:
        uintptr_t FindPattern(HANDLE hProcess, uintptr_t base, uintptr_t size, BYTE* sign, char* mask);
        bool DataCompare(BYTE* data, BYTE* sign, char* mask);
    };
}

namespace SDK
{



    class UObject
    {
    public:
        virtual ~UObject() = default; // Virtual destructor if the class has vtable

    private:
        char __pad0x10[0x28]; // UObject base padding
    };



    class UWorld : public UObject
    {
    public:

        UGameInstance* OwningGameInstance()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::GWorld);
            auto addr = read<uintptr_t>(base + Offsets::UWorld::OwningGameInstance);
            return reinterpret_cast<UGameInstance*>(addr);
        }

        AGameState* GameState()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::GWorld);
            auto addr = read<uintptr_t>(base + Offsets::UWorld::GameState);
            return reinterpret_cast<AGameState*>(addr);
        }

        ULevel* PersistentLevel()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::GWorld);
            auto addr = read<uintptr_t>(base + Offsets::UWorld::PersistentLevel);
            return reinterpret_cast<ULevel*>(addr);
        }

        ULevel* Levels() const
        {
            uintptr_t base = reinterpret_cast<uintptr_t>(this);
            uintptr_t arrayAddr = read<uintptr_t>(base + Offsets::UWorld::Level);
            return reinterpret_cast<ULevel*>(arrayAddr);
        }

        int LevelsCount() const
        {
            uintptr_t base = reinterpret_cast<uintptr_t>(this);
            int arrayAddr = read<int>(base + Offsets::UWorld::Level + 0x8);
            return arrayAddr;
        }
    private:
        char padding[0x8A0 - sizeof(UObject)];  // 0x8A0 - 0x28 = 0x878

    };


    class AActor : public UObject
    {
    public:
        AActor* GetById(int i)
        {
            return reinterpret_cast<AActor*>(read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + i * sizeof(uintptr_t)));
        }

        USceneComponent* RootComponent()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::AActor::RootComponent);
            return reinterpret_cast<USceneComponent*>(addr);
        }

        uint32_t Index()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uint32_t>(base + Offsets::AActor::ActorID);
            return addr;
        }

        float CustomTimeDilation()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<float>(base + Offsets::AActor::CustomTimeDilation);
            return addr;
        }
    private:
        char __padAActor[0x378];
    };


    class ULevel : public UObject
    {
    public:
        ULevel* GetById(int i)
        {
            return reinterpret_cast<ULevel*>(read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + i * sizeof(uintptr_t)));
        }

        AActor* GetActors() const
        {
            uintptr_t base = reinterpret_cast<uintptr_t>(this);
            uintptr_t actorsAddr = read<uintptr_t>(base + 0xA0);  // TArray IS at this address

            // Create and return TArray object
            return reinterpret_cast<AActor*>(actorsAddr);
        }

        int GetActorsCount() const
        {
            uintptr_t base = reinterpret_cast<uintptr_t>(this);
            int actorsAddr = read<int>(base + 0xA0 + 0x8);  // TArray IS at this address

            // Create and return TArray object
            return actorsAddr;
        }

    private:
        // Just padding, NO m_Actors member!
        char __pad[0x300 - 0x28];  // Full padding
    };

    class UAthenaGameViewportClient
    {
    private: 
        uintptr_t GetWorldOffset()
        {
            return Offsets::useXbx ? Offsets::XbxGWorld : Offsets::SteamGWorld;
        }
        uintptr_t GetNameOffset()
        {
            return Offsets::useXbx ? Offsets::XbxGNames : Offsets::SteamGNames;
        }
        uintptr_t GetObjectsOffset()
        {
            return Offsets::useXbx ? Offsets::XbxGObjects : Offsets::SteamGObjects;
        }

    public:
        UWorld* GetGWorldLocation()
        {
            auto addr = read<uintptr_t>(BaseId + GetWorldOffset());
            return reinterpret_cast<UWorld*>(addr);
        }

        FNameEntry* GetGNameLocation()
        {
            auto addr = read<uintptr_t>(BaseId + GetNameOffset());
            return reinterpret_cast<FNameEntry*>(addr);
        }

        uintptr_t GetGObjectsLocation()
        {
            auto addr = read<uintptr_t>(BaseId + GetObjectsOffset());
            return addr;
        }
    };

    inline UAthenaGameViewportClient* AthenaGameViewportClient;


    inline UWorld* World;




    class AGameState
    {
    public:

    };

    class UGameInstance
    {
    public:
        UPlayer* LocalPlayer()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::OwningGameInstance);
            auto arr = read<uintptr_t>(base + Offsets::UGameInstance::LocalPlayers);
            auto addr = read<uintptr_t>(arr);
            return reinterpret_cast<UPlayer*>(addr);
        }
    };

    inline UGameInstance* OwningGameInstance;



    class UPlayer
    {
    public:
        APlayerController* PlayerController()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::LocalPlayers);
            auto addr = read<uintptr_t>(base + Offsets::UPlayer::PlayerController);
            return reinterpret_cast<APlayerController*>(addr);
        }
    };



    

    class APawn : public AActor
    {
    public:
        APlayerState* PlayerState()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn);
            auto addr = read<uintptr_t>(base + Offsets::APawn::PlayerState);
            return reinterpret_cast<APlayerState*>(addr);
        }

        Vector3 ControlInputVector()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn);
            auto addr = read<Vector3>(base + Offsets::APawn::ControlInputVector);
            return (addr);
        }

        Vector3 SetControlInputVector(Vector3 New)
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn);
            auto addr = write<Vector3>(base + Offsets::APawn::ControlInputVector, New);
            return (addr);
        }


        //Vector3 ControlInputVector()
        //{
        //    return read<Vector3>(reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn) + Offsets::APawn::ControlInputVector);
        //}

        //Vector3 SetControlInputVector(Vector3 New)
        //{
        //    return write<Vector3>(reinterpret_cast<uintptr_t>(Cache::AcknoledgedPawn) + Offsets::APawn::ControlInputVector, New);
        //}
    };


    class UCharacterMovementComponent
    {
    public:
        uint8_t MovementMode()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
          //  std::cout << base << std::endl; // now gives a value
            auto addr = read<uint8_t>(base + Offsets::UCharacterMovementComponent::MovementMode);
            return addr;
        }
    };



    class ACharacter : public APawn
    {
    public:
        UCharacterMovementComponent* CharacterMovement()
        {
            auto base = reinterpret_cast<uintptr_t>(this);
            auto addr = read<uintptr_t>(base + Offsets::ACharacter::CharacterMovement);
         //   std::cout << "MoveComp addr: " << std::hex << addr << std::endl;
            return reinterpret_cast<UCharacterMovementComponent*>(addr);
        }
    };


    class AController : public AActor
    {
    public:
        FRotator ControlRotation()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<FRotator>(base + Offsets::APlayerController::ControlRotation);
            return addr;
        }

        ACharacter* Character()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<uintptr_t>(base + Offsets::APlayerController::Character);
            return reinterpret_cast<ACharacter*>(addr);
        }
    };
    class APlayerController : public AController
    {
    public:
        APawn* AcknowledgedPawn()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<uintptr_t>(base + Offsets::APlayerController::AcknowledgedPawn);
            return reinterpret_cast<APawn*>(addr);
        }

        APlayerCameraManager* PlayerCameraManager()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerController);
            auto addr = read<uintptr_t>(base + Offsets::APlayerController::PlayerCameraManager);
            return reinterpret_cast<APlayerCameraManager*>(addr);
        }

    };

    inline APlayerController* PlayerController;





    class USceneComponent
    {
    public:
        Vector3 RelativeLocation()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::RootComponent);
            auto addr = read<Vector3>(base + Offsets::USceneComponent::WorldLocation);
            return addr;
        }

        Vector3 RelativeRotation()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::RootComponent);
            auto addr = read<Vector3>(base + Offsets::USceneComponent::WorldRotation);
            return addr;
        }

        Vector3 Scale3D()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::RootComponent);
            auto addr = read<Vector3>(base + Offsets::USceneComponent::Scale3D);
            return addr;
        }

        AActor* AttachParent()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::RootComponent);
            auto addr = read<uintptr_t>(base + Offsets::USceneComponent::AttachParent);
            return reinterpret_cast<AActor*>(addr);
        }
    };

    class APlayerState
    {
    public:
        FString PlayerName()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerState);
            auto addr = read<FString>(base + Offsets::APlayerState::PlayerName);
            return addr;
        }

        int32_t PlayerId()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::PlayerState);
            auto addr = read<int32_t>(base + Offsets::APlayerState::PlayerId);
            return addr;
        }
    };

    class APlayerCameraManager
    {
    public:
        FCameraCacheEntry* CameraCache()
        {
            auto base = reinterpret_cast<uintptr_t>(Cache::CameraManager);
            auto addr = read<uintptr_t>(base + Offsets::APlayerCameraManager::CameraCache);
            return reinterpret_cast<FCameraCacheEntry*>(addr);
        }
        float GetDefaultFov()
        {
            return read<float>(reinterpret_cast<uintptr_t>(Cache::CameraManager) + Offsets::APlayerCameraManager::DefaultFOV + 0x4);
        }
        float SetFOV(float New)
        {
            return write<float>(reinterpret_cast<uintptr_t>(Cache::CameraManager) + Offsets::APlayerCameraManager::DefaultFOV + 0x4, New);
        }
    };

    inline APlayerCameraManager* PlayerCameraManager;

    class AAthenaCharacter : public ACharacter
    {
    public:

    private:
        char _padding[0xc50];
    };

    class UWieldedItemComponent
    {
    public:

    };

    class AAthenaPlayerCharacter : public AAthenaCharacter
    {
    public:

    private:
        char _padding[0x27e0];

    };

    class UDrunkennessComponent
    {
    public:

    };

    class UDrowningComponent
    {
    public:

    };

    class UAthenaCharacterMovementComponent : public UCharacterMovementComponent
    {
    public:
    };

    class AShip : public AActor
    {
    public:

    private:
        char _ppadding[0x1960];
    };


    class AHullDamage : public AActor
    {
    public:

    };


    // Global Classes

    class _UClass
    {
    public:
        bool IsPointerValid(uintptr_t Address);
        bool IsVector3Valid(Vector3 Vector);
        bool IsFloatValid(float flt);
    };

    inline _UClass* UClass;

    class FNameEntry
    {
    public:
        std::string GetNameByIndex(uint32_t index);
    private:
        int ChunkSize = 0x4000;
        int Offset = 0xC;
    };

    inline FNameEntry* FName;




    class USkeletalMeshComponent
    {
    public:
        Vector3 GetSocketLocation(uint64_t UMeshComponent, int32_t BoneIndex);

    };

    inline USkeletalMeshComponent* SkeletalMeshComponent;


}

typedef struct _EntityShips
{
    SDK::AActor* ActorPawn;   // Actor pointer
    SDK::USceneComponent* ActorRoot;   // Root component
    int ActorId;          
    std::string ActorClass;
} EntityShips;

inline std::vector<EntityShips> Ships;



typedef struct _EntityPlayers
{
    SDK::AActor* ActorPawn;   // Actor pointer
    SDK::USceneComponent* ActorRoot;   // Root component
    int ActorId;          
    std::string ActorClass; 
} EntityPlayers;

inline std::vector<EntityPlayers> Players;


typedef struct _EntityWorldEvents
{
    SDK::AActor* ActorPawn;   // Actor pointer
    SDK::USceneComponent* ActorRoot;   // Root component
    int ActorId;
    std::string ActorClass;
} EntityWorldEvents;

inline std::vector<EntityWorldEvents> WorldEvents;


typedef struct _EntityWorld
{
    SDK::AActor* ActorPawn;   // Actor pointer
    SDK::USceneComponent* ActorRoot;   // Root component
    int ActorId;
    std::string ActorClass;
} EntityWorld;

inline std::vector<EntityWorld> World;