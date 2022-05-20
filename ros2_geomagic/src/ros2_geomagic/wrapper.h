#pragma once

namespace haptic {

namespace geomagic {
	
#ifndef HD_EXPORT_H_DEFINE
#define HD_EXPORT_H_DEFINE

#if defined(WIN32)
#  ifdef HD_EXPORTS
#     define HDAPI __declspec(dllexport)
#  else
#     define HDAPI __declspec(dllimport)
#  endif
#  define HDAPIENTRY  __stdcall
#  define HDCALLBACK  __stdcall
#endif /* WIN32 */

#if defined(linux)
#  define HDAPI
// #  define HDAPIENTRY  __attribute__((stdcall))
// #  define HDCALLBACK  __attribute__((stdcall))
#  define HDAPIENTRY  
#  define HDCALLBACK  
#endif /* linux */

#if defined(__APPLE__)
#  define HDAPI
#  define HDAPIENTRY
#  define HDCALLBACK
#endif /* __APPLE__ */

#endif /* HD_EXPORT_H_DEFINE */	

/* Maximum value an `unsigned short int' can hold.  (Minimum is 0).  */
#undef USHRT_MAX
#if __SHRT_MAX__ == __INT_MAX__
# define USHRT_MAX (SHRT_MAX * 2U + 1U)
#else
# define USHRT_MAX (SHRT_MAX * 2 + 1)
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
typedef HDCallbackCode (HDCALLBACK *HDSchedulerCallback)(void *pUserData); 

typedef struct      
{      
    HDerror errorCode; /* The HD_ error code */      
    int internalErrorCode; /* The original internal device-generated error */      
    HHD hHD; /* The handle of the current device when the error occurred */      
} HDErrorInfo;      


HDAPI void HDAPIENTRY hdMakeCurrentDevice(HHD hHD);

HDAPI HDstring HDAPIENTRY hdGetErrorString(HDerror errorCode);

HDAPI HDErrorInfo HDAPIENTRY hdGetError();

HDAPI void HDAPIENTRY hdBeginFrame(HHD hHD);

HDAPI void HDAPIENTRY hdGetIntegerv(HDenum pname, HDint *params);

HDAPI void HDAPIENTRY hdGetDoublev(HDenum pname, HDdouble *params);

HDAPI void HDAPIENTRY hdSetDoublev(HDenum pname, const HDdouble *params);

HDAPI void HDAPIENTRY hdEndFrame(HHD hHD);

HDAPI HHD HDAPIENTRY hdInitDevice(HDstring pConfigName);

HDAPI void HDAPIENTRY hdEnable(HDenum cap);

HDAPI void HDAPIENTRY hdStartScheduler();

HDAPI HDSchedulerHandle HDAPIENTRY hdScheduleAsynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority);

HDAPI void HDAPIENTRY hdScheduleSynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority);

HDAPI void HDAPIENTRY hdUnschedule(HDSchedulerHandle handle);

HDAPI void HDAPIENTRY hdStopScheduler();

HDAPI void HDAPIENTRY hdDisableDevice(HHD hHD);

}

}
