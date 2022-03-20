/******************************************************************************
*       SOFA, Simulation Open-Framework Architecture, version 1.0 RC 1        *
*                (c) 2006-2011 MGH, INRIA, USTL, UJF, CNRS                    *
*                                                                             *
* This library is free software; you can redistribute it and/or modify it     *
* under the terms of the GNU Lesser General Public License as published by    *
* the Free Software Foundation; either version 2.1 of the License, or (at     *
* your option) any later version.                                             *
*                                                                             *
* This library is distributed in the hope that it will be useful, but WITHOUT *
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or       *
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License *
* for more details.                                                           *
*                                                                             *
* You should have received a copy of the GNU Lesser General Public License    *
* along with this library; if not, write to the Free Software Foundation,     *
* Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301 USA.          *
*******************************************************************************
*                               SOFA :: Plugins                               *
*                                                                             *
* Authors: The SOFA Team and external contributors (see Authors.txt)          *
*                                                                             *
* Contact information: contact@sofa-framework.org                             *
******************************************************************************/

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

}

}