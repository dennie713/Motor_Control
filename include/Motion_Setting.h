#ifndef SETTING
#define SETTING

    #include <conio.h>
    #include <stdio.h>
    #include <math.h>
    #include <fstream>
    #include <string>
    #include <fstream>
    #define AXIS 1
    #define PI 3.1415926
    #define SamplingTime 0.001
    //#define Data_count 5
    const double CircleRad = 2.0 * PI;
    const double MaxVoltage = 10 ;
    // Declare global variables as extern
    int count_initial;
    int TimerFlag;
    int motion_state;
    double ie;
    int StayCount;
    double num1;
    double num2;
    double num3;
    std::string MouseID;
    int command_count_now;
    double tt;
    std::ofstream SaveDataFile_Motion;
    std::ofstream SaveDataFile_Mouse;
    class Motion {
    public:
        struct {
            struct {
                double  P_gain = 0;
            } Ploop;
            struct {
                double  P_gain = 2.3 * 0.3; //2.3
                double  I_gain = 15 * 1;//15 //18

            } Vloop;
        }Controller;
        struct {
            std::string setting;
            std::string CurrentType;
            int MotionType = 0;
            int CurveType = 0;
            int PreType = 0;
            double Smax = 0;//rad
            double Turns = 0;
            double Vmax = 0;//rad/s
            double Amax = 0;//rad/s^2
            double Aavg = 0;//rad/s
            double Factor = 0;
            double T[7] = {0.0};//T[0~2]:Tcurve
         }Parameter;
        struct {
        	double IPS_setting = 0;
            double G_setting = 0;
            double Radian_setting = 0;
            double Measure_radian = 0;
            std::string setting;
            double CPI;
            double IPS_Start = 0;
            double IPS_interval = 0;
            double IPS_End = 0;
            double G_Start = 0;
            double G_interval = 0;
            double G_End = 0;
        } TestMouseParameter;
        struct {
            int testR = 0;
            int Testcount = 0;//測試次數
            int continuous = 0;//連續測試
            int continuous_countV = 0;//連續測試第幾次
            int continuous_countG = 0;//連續測試第幾次
        }Mode;
    };
    Motion motion;
#endif

