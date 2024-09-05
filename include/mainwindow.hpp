#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#define VC_EXTRALEAN
#include <thread>
#include <atomic>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <string>
#include <cstdio>
#include <iostream>
#include <functional>

//--mouse--//
#include <Windows.h>
//--motion--//
#include "../include/IMCDriver.h"
#include "../include/IMCDefine.h"

class MyThread {
public:
    //---thread---//
    void run();
    void stop();
private:
    bool quit;
    void get_status(std::function<void(std::string)> show_status);
    //--window mouse regist--//
    // void mouse_regist();
    static void filename();
    //---log data---//

    std::string logName;
    static void start_log(std::string fileName,std::string file_class);
    static void log_data(std::string data_string,std::string file_class);
    static void end_log(std::string file_class);
    static std::string current_time();
    //---motion function--//
    void Motion_Initialization();
    void MotionCard_CloseCard();
    void MotionCard_Servo_On();
    void MotionCard_Servo_Off();
    static void MotionCard_Encoder();
    static void MotionCard_DAC();
    static void MotionCard_ADC(float(&ADCVoltage)[8]);
    void Toolbox_LSF_Initialization();
    static void Toolbox_LSF();
    //--motion step--//
    void MotionCard_ChangeTimer(TMRISR Timer);
    static void __stdcall Timer_Stay(TMRINT *pstINTSource);
    static void __stdcall InitialPos(TMRINT *pstINTSource);
    static void __stdcall Tracking(TMRINT *pstINTSource);
    static void Control_Feedback();
public:


};
void motion_time_generation(double Smax, double Vmax, double Amax, int CurveType);
void click_data_plot();
void cmd_display();
// void input_setting(double Smax, double RateTorque, double RateSpeed, int Amax, int Vmax, int MotionType, int CurveType);
void Command_generation(int CurveType, int MotionType);
void esc();
void checkEscapeKey();
void InputParams();


#endif
