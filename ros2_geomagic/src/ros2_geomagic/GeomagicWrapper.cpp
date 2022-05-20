#include "wrapper.h"
#include <HD/hd.h>
#include <HDU/hdu.h>
#include <HDU/hduError.h>
#include <HDU/hduVector.h>

namespace haptic {

namespace geomagic {
	
HDAPI void HDAPIENTRY hdMakeCurrentDevice(HHD hHD) {
	::hdMakeCurrentDevice(hHD);
}

HDAPI HDstring HDAPIENTRY hdGetErrorString(HDerror errorCode) {
	return ::hdGetErrorString(errorCode);
}

HDAPI HDErrorInfo HDAPIENTRY hdGetError() {
	const ::HDErrorInfo & err = ::hdGetError();	
	return *((HDErrorInfo*) &err);
}

HDAPI void HDAPIENTRY hdBeginFrame(HHD hHD) {
	::hdBeginFrame(hHD);
}

HDAPI void HDAPIENTRY hdGetIntegerv(HDenum pname, HDint *params) {
	::hdGetIntegerv(pname,params);
}

HDAPI void HDAPIENTRY hdGetDoublev(HDenum pname, HDdouble *params) {
	::hdGetDoublev(pname, params);
}

HDAPI void HDAPIENTRY hdSetDoublev(HDenum pname, const HDdouble *params) {
	::hdSetDoublev(pname, params);
}

HDAPI void HDAPIENTRY hdEndFrame(HHD hHD) {
	::hdEndFrame(hHD);
}

HDAPI HHD HDAPIENTRY hdInitDevice(HDstring pConfigName) {
	return ::hdInitDevice(pConfigName);
}

HDAPI void HDAPIENTRY hdEnable(HDenum cap) {
	::hdEnable(cap);
}

HDAPI void HDAPIENTRY hdStartScheduler() {
	::hdStartScheduler();
}

HDAPI HDSchedulerHandle HDAPIENTRY hdScheduleAsynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority) {
	return ::hdScheduleAsynchronous(pCallback,pUserData,nPriority);
}

HDAPI void HDAPIENTRY hdScheduleSynchronous(HDSchedulerCallback pCallback, void *pUserData, HDushort nPriority) {
	::hdScheduleSynchronous(pCallback,pUserData,nPriority);
}

HDAPI void HDAPIENTRY hdUnschedule(HDSchedulerHandle handle) {
    ::hdUnschedule(handle);
}

HDAPI void HDAPIENTRY hdStopScheduler() {
    ::hdStopScheduler();
}

HDAPI void HDAPIENTRY hdDisableDevice(HHD hHD) {
    ::hdDisableDevice(hHD);
}

}

}
