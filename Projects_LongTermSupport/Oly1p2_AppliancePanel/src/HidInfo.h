#ifndef __HID_INFO_H__
#define __HID_INFO_H__

#include "Hid.h"
#include "Plugin_FrameGrabber.h"

Plugin_FrameGrabberContext_t FrameGrabberContext;

CRQ_HID_t InitHidAndReportHandlers(Sensor_t *sensor);

#endif //__HID_INFO_H__
