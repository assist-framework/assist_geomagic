#include "wrapper.h"
#include <HD/hd.h>

namespace assist::haptics::geomagic {
	
ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdMakeCurrentDevice(HHD hHD) {
	::hdMakeCurrentDevice(hHD);
}

ASSIST_GEOMAGIC_HD_API HDstring ASSIST_GEOMAGIC_HD_CALL hdGetErrorString(HDerror errorCode) {
	return ::hdGetErrorString(errorCode);
}

ASSIST_GEOMAGIC_HD_API HDErrorInfo ASSIST_GEOMAGIC_HD_CALL hdGetError() {
	const ::HDErrorInfo err = ::hdGetError();	
	return {err.errorCode, err.internalErrorCode, err.hHD};
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdBeginFrame(HHD hHD) {
	::hdBeginFrame(hHD);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdGetIntegerv(HDenum pname, HDint *params) {
	::hdGetIntegerv(pname,params);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdGetDoublev(HDenum pname, HDdouble *params) {
	::hdGetDoublev(pname, params);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdSetDoublev(HDenum pname, const HDdouble *params) {
	::hdSetDoublev(pname, params);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdEndFrame(HHD hHD) {
	::hdEndFrame(hHD);
}

ASSIST_GEOMAGIC_HD_API HHD ASSIST_GEOMAGIC_HD_CALL hdInitDevice(HDstring pConfigName) {
	return ::hdInitDevice(pConfigName);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdEnable(HDenum cap) {
	::hdEnable(cap);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdStartScheduler() {
	::hdStartScheduler();
}

ASSIST_GEOMAGIC_HD_API HDSchedulerHandle ASSIST_GEOMAGIC_HD_CALL hdScheduleAsynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority) {
	return ::hdScheduleAsynchronous(pCallback,pUserData,nPriority);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdScheduleSynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority) {
	::hdScheduleSynchronous(pCallback,pUserData,nPriority);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdUnschedule(HDSchedulerHandle handle) {
    ::hdUnschedule(handle);
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdStopScheduler() {
    ::hdStopScheduler();
}

ASSIST_GEOMAGIC_HD_API void ASSIST_GEOMAGIC_HD_CALL hdDisableDevice(HHD hHD) {
    ::hdDisableDevice(hHD);
}

}
