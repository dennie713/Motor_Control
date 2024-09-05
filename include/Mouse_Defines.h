#ifndef DEFINE
#define DEFINE
    //#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
	// Registering raw input devices
#ifndef HID_USAGE_PAGE_GENERIC
#define HID_USAGE_PAGE_GENERIC ((unsigned short) 0x01)
#endif
#ifndef HID_USAGE_GENERIC_MOUSE
#define HID_USAGE_GENERIC_MOUSE ((unsigned short) 0x02)
#endif
#include <iostream>
using std::to_string;
std::string data_string;
int error_code = 0;
class MyData {
public:
    struct  {
        int sumx = 0;
        int sumy = 0;
        int CPI = 1600; //預設CPI
        std::string last_time; 
        int MousePID = 0;
    }MouseData;
    struct  {
        double PosCmd = 0;
        double VelCmd = 0;
        double AccCmd = 0;
        double Pos = 0;
        double Vel = 0;
        double TorCtrl = 0;
    }MotorData;
    struct {
        std::string MouseFileName;
        std::string MotionFileName;
        std::string DirectoryPath;
        std::string Extension;
    }FileName;
};
class Device {
public:

    struct {
        double  Inertia = 0;
        double  Diameter = 0;
        double  Mass = 0;//確認是否需要
    } Disk;
    struct {
        double  Inertia = 0;
        double  RateSpeed = 0;
        double  RateTorque = 0;
    } Motor;

};

MyData mydata;
Device device;

#endif