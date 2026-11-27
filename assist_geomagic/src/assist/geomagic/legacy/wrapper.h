#pragma once

#include <climits>

namespace assist::haptics::geomagic {
	
#ifdef _WIN32
#  ifdef assist_geomagic_EXPORTS
#    define ASSIST_GEOMAGIC_HD_API __declspec(dllexport)
#  else
#    define ASSIST_GEOMAGIC_HD_API __declspec(dllimport)
#  endif
#  define ASSIST_GEOMAGIC_HD_CALL __stdcall
#else
#  define ASSIST_GEOMAGIC_HD_API
#  define ASSIST_GEOMAGIC_HD_CALL
#endif

#define HD_CALLBACK_DONE     0
#define HD_CALLBACK_CONTINUE 1
#define HD_SUCCESS                         0x0000      
#define HD_DEVICE_ERROR(X) (((X).errorCode) != HD_SUCCESS)
#define HD_CURRENT_BUTTONS                 0x2000      	
#define HD_CURRENT_TRANSFORM               0x2052      
#define HD_CURRENT_JOINT_ANGLES            0x2100      
#define HD_CURRENT_GIMBAL_ANGLES           0x2150      	
#define HD_CURRENT_FORCE                   0x2700      	
#define HD_INVALID_HANDLE                  0xFFFFFFFF      
#define HD_FORCE_OUTPUT                    0x4000       
#define HD_DEVICE_BUTTON_1                 (1 << 0)      
#define HD_DEVICE_BUTTON_2                 (1 << 1)      

#define HD_MAX_SCHEDULER_PRIORITY          USHRT_MAX      
#define HD_MIN_SCHEDULER_PRIORITY          0      
#define HD_DEFAULT_SCHEDULER_PRIORITY      ((HD_MAX_SCHEDULER_PRIORITY + HD_MIN_SCHEDULER_PRIORITY)/2)      
	
typedef double HDdouble;
typedef unsigned int HHD;      
typedef unsigned long HDSchedulerHandle;
typedef unsigned int HDerror;      
typedef unsigned int HDCallbackCode;
typedef const char *HDstring;      
typedef unsigned int HDenum;      
typedef int HDint;   
typedef unsigned short HDushort;    
typedef HDCallbackCode (ASSIST_GEOMAGIC_HD_CALL *HDSchedulerCallback)(void *pUserData); 

typedef struct      
{      
    HDerror errorCode; /* The HD_ error code */      
    int internalErrorCode; /* The original internal device-generated error */      
    HHD hHD; /* The handle of the current device when the error occurred */      
} HDErrorInfo;      


ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdMakeCurrentDevice(HHD hHD);

ASSIST_GEOMAGIC_HD_API HDstring ASSIST_GEOMAGIC_HD_CALL hdGetErrorString(HDerror errorCode);

ASSIST_GEOMAGIC_HD_API HDErrorInfo ASSIST_GEOMAGIC_HD_CALL hdGetError();

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdBeginFrame(HHD hHD);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdGetIntegerv(HDenum pname, HDint *params);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdGetDoublev(HDenum pname, HDdouble *params);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdSetDoublev(HDenum pname, const HDdouble *params);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdEndFrame(HHD hHD);

ASSIST_GEOMAGIC_HD_API HHD ASSIST_GEOMAGIC_HD_CALL hdInitDevice(HDstring pConfigName);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdEnable(HDenum cap);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdStartScheduler();

ASSIST_GEOMAGIC_HD_API HDSchedulerHandle ASSIST_GEOMAGIC_HD_CALL hdScheduleAsynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdScheduleSynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdUnschedule(HDSchedulerHandle handle);

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdStopScheduler();

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdDisableDevice(HHD hHD);

}
