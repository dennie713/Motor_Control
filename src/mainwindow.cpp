#include "../include/mainwindow.hpp"
// #include "./ui_mainwindow.h"
#include "../include/Mouse_Defines.h"
#include "../include/Motion_Setting.h"
// #include <QTextEdit>
// #include <QKeyEvent>
#include <cstdio>
#include <iostream>
#include <fstream>
// #include <QProcess>
#include <string>
// #include <QCoreApplication>
// #include <QDir>
// #include <QFileInfo>
// #include <QDebug>
// #include <QFileInfoList>
// #include <QSplashScreen>
// #include <QApplication>
#include <chrono>
#include <thread>
#include <cstdlib>  // For std::atof
#include <limits>
#include <windows.h> // For Windows API functions

std::atomic<bool> stopRequested(false);
bool quit;
MyThread t1;

void click_data_plot(){//執行完後可以自動畫圖
	//----開啟python----//
	// 要傳遞給 Python 腳本的文件路徑
	std::string path1 = "../build/IPS750_G50_F_motion.txt" ;//+ mydata.FileName.MotionFileName;
	// Python 腳本檔案的路徑
	// std::string scriptPath = "C:/Users/vscla/Desktop/ASUS/cmake_mouse_boundary_v9_1/build/python_plot/main.py";
	std::string scriptPath = "D:/ASUS_program_code/asus_code_backup/cmake_mouse_boundary_v9_1/build/python_plot/main.py";
	// 構造命令字串
	std::string command = "python " + scriptPath + " " + path1;
	// 执行命令
	int result = system(command.c_str());
	std::cout << "Command: " << command << std::endl;
}

void cmd_display(){//ui顯示設定
	if(motion_state == 0 && TimerFlag == 5){
		if(motion.Mode.testR == 1){
			motion.Mode.testR = 0;
		}
			std::cout << "---------- close card ----------"<< std::endl;
			std::cout << "--------- 待機中 ----------"<< std::endl;
		
	}
	if(motion_state == 1 && TimerFlag == 1){
		std::cout <<"---------- initial ----------"<< std::endl;//馬達初始化
	}
	else if(motion_state == 1 && TimerFlag == 2){
		std::cout <<"---------- tracking ----------"<< std::endl;//規劃軌跡追蹤
	}
	else if(motion_state == 1 && TimerFlag == 5){
		std::cout <<"---------- tracking_end ----------"<< std::endl;//追蹤完成
	}
	// error_signal();
	if(error_code == 0){
		motion.Mode.Testcount = 99;
		motion.Mode.continuous = 0;
		motion.Mode.continuous_countV = 0;
		motion.Mode.continuous_countG = 0;
		t1.stop();
	}
}
void motion_time_generation(double Smax, double Vmax, double Amax, int CurveType){//運動軌跡時間規劃
	// motion.Parameter.Smax = Smax;
	// motion.Parameter.Vmax = Vmax;
	// motion.Parameter.Amax = Amax;
	// motion.Parameter.CurveType = CurveType;
	error_code = 0;
	if(Vmax > 50*CircleRad || motion.Parameter.Amax > 4500){//3000rpm,50G = 3924
		error_code = 3;	
	}
	motion.Parameter.Aavg = 0.75 * motion.Parameter.Amax;

	if(motion.Parameter.CurveType == 1){//S
			motion.Parameter.T[0] = 0;
			motion.Parameter.T[1] = 0;
			motion.Parameter.T[2] = motion.Parameter.Vmax/motion.Parameter.Aavg;//Ta
			motion.Parameter.T[3] = (motion.Parameter.Smax-motion.Parameter.Vmax*motion.Parameter.T[2])/motion.Parameter.Vmax;//Ts
			motion.Parameter.T[4] = (2*motion.Parameter.Vmax)/motion.Parameter.Amax-motion.Parameter.T[2];//Tb
			motion.Parameter.T[5] = (motion.Parameter.T[2]-motion.Parameter.T[4])/2;//Tc
			if(motion.Parameter.T[3] < 0){
				error_code = 2;
			}
		}
	else if(motion.Parameter.CurveType == 2){//T
		motion.Parameter.T[0] = motion.Parameter.Vmax/motion.Parameter.Amax;//Tcurve:Ta_acc
		motion.Parameter.T[1] = motion.Parameter.Smax/motion.Parameter.Vmax-motion.Parameter.Vmax/motion.Parameter.Amax;//Tcurve:Ts
		motion.Parameter.T[2] = 0;
		motion.Parameter.T[3] = 0;
		motion.Parameter.T[4] = 0;
		motion.Parameter.T[5] = 0;
		if(motion.Parameter.T[1] < 0){
				error_code = 2;
			}
	}
	else if(motion.Parameter.CurveType == 3){//T+S
		motion.Parameter.T[0] = motion.Parameter.Vmax/motion.Parameter.Amax;//Tcurve:Ta_acc
		motion.Parameter.T[1] = 0;//Tcurve:Ts
		motion.Parameter.T[2] = 0;
		motion.Parameter.T[3] = 0;
		motion.Parameter.T[4] = 0;
		motion.Parameter.T[5] = 0;
		if(motion.Parameter.T[1] < 0){
				error_code = 2;
			}
	}
	else if(motion.Parameter.CurveType == 4){//S+T
		motion.Parameter.T[0] = motion.Parameter.Vmax/motion.Parameter.Amax;//Tcurve:Ta_acc
		motion.Parameter.T[1] = motion.Parameter.Smax/motion.Parameter.Vmax-motion.Parameter.Vmax/motion.Parameter.Amax;//Tcurve:Ts
		motion.Parameter.T[2] = 0;
		motion.Parameter.T[3] = 0;
		motion.Parameter.T[4] = 0;
		motion.Parameter.T[5] = 0;
		if(motion.Parameter.T[1] < 0){
				error_code = 2;
			}
	}		
}

//---log data function---//
std::string MyThread::current_time() {//目前時間
  std::chrono::system_clock::time_point tp = std::chrono::system_clock::now(); 
  time_t raw_time = std::chrono::system_clock::to_time_t(tp);
  struct tm  *timeinfo  = std::localtime(&raw_time);
  char buf[24] = {0};
  strftime(buf, 24, "%Y-%m-%d\t%H:%M:%S.", timeinfo);
  std::chrono::milliseconds ms = std::chrono::duration_cast<std::chrono::milliseconds>(tp.time_since_epoch());
  std::string milliseconds_str =  std::to_string(ms.count() % 1000); 
  if (milliseconds_str.length() < 3) {
      milliseconds_str = std::string(3 - milliseconds_str.length(), '0') + milliseconds_str;
  }
  return std::string(buf) + milliseconds_str;
}
void MyThread::start_log(std::string fileName,std::string file_class){//馬達數據紀錄
	if(file_class == "motion"){
    	//SaveDataFile_Motion.open(fileName, std::ofstream::out | std::ofstream::app);
		SaveDataFile_Motion.open(fileName, std::ofstream::out | std::ofstream::trunc);
	}

}
void MyThread::log_data(std::string data_string,std::string file_class){//馬達數據寫入檔案
	std::string modifyLog; 
	if(file_class == "motion"){
		modifyLog = "[" + motion.TestMouseParameter.setting + "]" + data_string;
	}

	std::string currentTime =  current_time();
		if(file_class == "motion"){
			SaveDataFile_Motion << currentTime + "\t" + modifyLog << std::endl;
		}
	
}
void MyThread::end_log(std::string file_class){//馬達數據結束紀錄
	if(file_class == "motion"){
    	SaveDataFile_Motion.close();
	}		
}
void MyThread::filename(){//馬達數據檔名設定
	switch (motion.Parameter.MotionType) {
	case 1:
		motion.Parameter.CurrentType = "F";
		break;
	case 2:
		motion.Parameter.CurrentType = "B";
		break;
	case 3:
		motion.Parameter.CurrentType = "FB"; //正反轉
		break;
	case 4:
		motion.Parameter.CurrentType = "BF"; //反正轉
		break;
	case 5:
		motion.Parameter.CurrentType = "FBFB"; //正反正反轉
		break;
	}
	motion.TestMouseParameter.setting = "Vel" + to_string((int)motion.Parameter.Vmax) + "_" + "Acc" +to_string((int)motion.Parameter.Amax) + "_" + motion.Parameter.CurrentType ;
	mydata.FileName.MotionFileName = motion.TestMouseParameter.setting + "_motion" + ".txt";
	start_log(mydata.FileName.MotionFileName,"motion");	
}

//---motion card function---//
void MyThread::Motion_Initialization(){//馬達初始化
	count_initial = 0;
	motion_state = 0;
	TimerFlag = 0;
	StayCount = 0;
	command_count_now = 0;
	ie = 0;

	int nRet = IMC_OpenDevice(0, 0);

	if (nRet == 0)
	{
		printf("Initialization Fails !\n-------------------------------------------------\n");
		esc();
		InputParams();
		motion_time_generation(motion.Parameter.Smax, motion.Parameter.Vmax, motion.Parameter.Amax, motion.Parameter.CurveType);
		Command_generation(motion.Parameter.CurveType, motion.Parameter.MotionType);
		t1.run();
	}
	else
	{

		IMC_GLB_ResetModule(RESET_ALL, 0);
		IMC_GLB_SetInterruptMask(IMC_ALL_INT_UNMASK, 0);
		int i = AXIS - 1;
		IMC_ENC_EnableInAInverse(i, 0, 0);	
		IMC_ENC_EnableInBInverse(i, 0, 0);	
		IMC_ENC_EnableInCInverse(i, 0, 0);	
		IMC_ENC_EnableInABSwap(i, 0, 0);
		IMC_ENC_SetInputFormat(i, ENC_FMT_AB, 0);
		IMC_ENC_SetInputRate(i, ENC_RATE_X4, 0);
		IMC_ENC_ClearCounter(i, 1, 0);
		IMC_ENC_ClearCounter(i, 0, 0);
		IMC_ENC_StartCounter(i, 1, 0);
		IMC_DAC_SelectSource(i, DAC_SOURCE_SOFT, 0);
		IMC_DAC_EnableChannel(i, 1, 0);
		for (int i = 0; i < 8; i++)
		{
			IMC_ADC_EnableChannel(i, 1, 0); // 開啟 ADC 功能	
		}
		IMC_DAC_StartConverter(1, 0);
		IMC_ADC_SetConverterMode(2, 0);
		IMC_ADC_StartConverter(1, 0); // 開始 ADC 轉換
		IMC_DAC_SetOutputVoltage(i, 0.0, 0);
		IMC_TMR_SetTimer(1000, 0);
		IMC_TMR_SetTimerEnable(1, 0);
		IMC_TMR_SetTimerIntEnable(1, 0);
		motion_state = 1;
	}
	
}
void MyThread::MotionCard_Servo_On(){//馬達servo on
	int i = AXIS - 1;
	IMC_LIO_SetServoOn(i, 0); // ServoOn
}
void MyThread::MotionCard_Servo_Off(){//馬達servo off
	int i = AXIS - 1;
	IMC_LIO_SetServoOff(i, 0); // ServoOff
}
void MyThread::MotionCard_CloseCard(){//
	IMC_TMR_SetTimerIntEnable(0, 0); // 關閉計時器中斷功能
	IMC_TMR_SetTimerEnable(0, 0); // 關閉計時器計時功能
	int i = AXIS - 1;
	IMC_DAC_SetOutputVoltage(i, 0.0, 0); // DAC 電壓清空
	IMC_DAC_StartConverter(0, 0); // 停止 DAC 轉換
	IMC_ENC_StartCounter(i, 0, 0); // 停止編碼器輸入
	IMC_DAC_EnableChannel(i, 0, 0); // 關閉 DAC 功能
	IMC_ADC_EnableChannel(i, 0, 0); // 關閉 ADC 功能
	IMC_CloseIfOpen(0);
	motion_state = 0;
	tt = 0;
}
void MyThread::MotionCard_ChangeTimer(TMRISR Timer)
{
	IMC_TMR_SetISRFunction(Timer, 0);
}
void MyThread::MotionCard_Encoder()
{//軸卡編碼器
	long MotorINCRPulse = { 0 };
	double MotorINCRRad = { 0.0 };
	int i = AXIS - 1;
	IMC_ENC_ReadCounter(i, &MotorINCRPulse, 0);
	MotorINCRRad = ((double)MotorINCRPulse / 10000.0)*CircleRad; // "馬達端"增量型編碼器數值[Rad] , 增量型編碼器設定一圈 2500*4個Pulse , 驅動器參數P1-46*軸卡4倍頻
	mydata.MotorData.Pos = -MotorINCRRad;
}
void MyThread::MotionCard_DAC()
{
	double MotorToCtrl = { 0.0 };
	double ControlSignal = 0;
	int i = AXIS - 1;
	if (mydata.MotorData.TorCtrl < -device.Motor.RateTorque)
	{
		mydata.MotorData.TorCtrl = -device.Motor.RateTorque;  // 負方向馬達轉矩限制
	}
	else if (mydata.MotorData.TorCtrl > device.Motor.RateTorque)
	{
		mydata.MotorData.TorCtrl = device.Motor.RateTorque;  // 正方向馬達轉矩限制
	}
	ControlSignal = (mydata.MotorData.TorCtrl / device.Motor.RateTorque) * MaxVoltage;
	//ControlSignal = 0;
	IMC_DAC_SetOutputVoltage(i, (float)ControlSignal, 0);
}
void MyThread::MotionCard_ADC(float(&ADCVoltage)[8])
{
	for (int i = 0; i < 8; i++)
	{
		IMC_ADC_GetInputVoltage(i, &ADCVoltage[i], 0); // 讀取ADC電壓
	}
}
void MyThread::Toolbox_LSF(){//馬達速度估測
	static double xTemp[4] = { 0.0 };
	for (int j = 0; j < 3; j++)
	{
		xTemp[j] = xTemp[j + 1];
	}
	xTemp[3] = mydata.MotorData.Pos;
	mydata.MotorData.Vel = (0.3 * xTemp[3] + 0.1 * xTemp[2] - 0.1 * xTemp[1] - 0.3 * xTemp[0]) / SamplingTime;
}
void MyThread::Toolbox_LSF_Initialization(){//估測方法初始化
	double Vel = { 0.0 };
	for (int i = 0; i < 4; i++)
	{
		MotionCard_Encoder();
		Toolbox_LSF();
	}
}

//---motion control function--//
void Command_generation(int CurveType, int MotionType){//運動軌跡命令產生
	int command_count = 0;
	int reverse_motion = 0;
	double t = (command_count_now)*SamplingTime;
	tt = tt + (command_count_now)*SamplingTime;
	double t1,t2,t3,t4,t5,t6,t7;
	if(motion.Parameter.CurveType == 1){//S
		t1 = motion.Parameter.T[5];//tc
		t2 = motion.Parameter.T[5] + motion.Parameter.T[4];//tc+tb
		t3 = motion.Parameter.T[2];//ta
		t4 = motion.Parameter.T[2] + motion.Parameter.T[3];//ta+ts
		t5 = motion.Parameter.T[2] + motion.Parameter.T[3] + motion.Parameter.T[5];
		t6 = motion.Parameter.T[2] + motion.Parameter.T[3] + motion.Parameter.T[5] + motion.Parameter.T[4];
		t7 = 2*motion.Parameter.T[2] + motion.Parameter.T[3];
		command_count = (int)((t7)/SamplingTime);
		if(0 < t && t <= t1){
			mydata.MotorData.AccCmd = motion.Parameter.Amax/t1*t;
		}
		else if(t1 < t && t <= t2){
			mydata.MotorData.AccCmd = motion.Parameter.Amax;
		}
		else if(t2 < t && t <= t3){
			mydata.MotorData.AccCmd = motion.Parameter.Amax-motion.Parameter.Amax/t1*(t-t2);
		}
		else if(t3 < t && t <= t4){
			mydata.MotorData.AccCmd = 0;
		}
		else if(t4 < t && t <= t5){
			mydata.MotorData.AccCmd = -motion.Parameter.Amax/t1*(t-t4);
		}
		else if(t5 < t && t <= t6){
			mydata.MotorData.AccCmd = -motion.Parameter.Amax;
		}
		else if(t6 < t && t <= t7){
			mydata.MotorData.AccCmd = -motion.Parameter.Amax + motion.Parameter.Amax/t1*(t-t6);
		}
		else{
			mydata.MotorData.AccCmd = 0;
		}
	}
	else if(motion.Parameter.CurveType == 2){//T
		t1 = motion.Parameter.T[0];//tc
		t2 = motion.Parameter.T[0] + motion.Parameter.T[1];
		t3 = 2*motion.Parameter.T[0] + motion.Parameter.T[1];
		command_count = (int)((t3)/SamplingTime);
		if(0 < t && t <= t1){
			mydata.MotorData.AccCmd =  motion.Parameter.Amax;
		}
		else if(t >= t1 && t <= t2){
			mydata.MotorData.AccCmd = 0;
		}
		else if(t>=t2 && t<=t3){
			mydata.MotorData.AccCmd = -motion.Parameter.Amax;
		}
		else{
			mydata.MotorData.AccCmd = 0;
		}
	}
	else if(motion.Parameter.CurveType == 3){//T+S
		t1 = motion.Parameter.T[0];//tc
		t2 = motion.Parameter.T[0] + motion.Parameter.T[1];
		t3 = 2*motion.Parameter.T[0] + motion.Parameter.T[1];
		command_count = (int)((t3)/SamplingTime);
	}
	else if(motion.Parameter.CurveType == 4){//S+T
		t1 = motion.Parameter.T[0];//tc
		t2 = motion.Parameter.T[0] + motion.Parameter.T[1];
		t3 = 2*motion.Parameter.T[0] + motion.Parameter.T[1];
		 command_count = (int)((t3)/SamplingTime);
	}
	else{
	}
	//motion_type運動規劃
	if(motion.Parameter.MotionType == 1 || motion.Parameter.MotionType == 3 || motion.Parameter.MotionType == 5 || motion.Parameter.MotionType == 7){//正轉,正反轉,正反-正反轉
		mydata.MotorData.AccCmd = mydata.MotorData.AccCmd;
	}
	else if (motion.Parameter.MotionType == 2 || motion.Parameter.MotionType == 4 || motion.Parameter.MotionType == 6){//反轉,反正轉,反轉(配合MotionType 5)
		mydata.MotorData.AccCmd = -mydata.MotorData.AccCmd;
	}

	mydata.MotorData.VelCmd = mydata.MotorData.VelCmd + mydata.MotorData.AccCmd * SamplingTime;
	mydata.MotorData.PosCmd = mydata.MotorData.PosCmd + mydata.MotorData.VelCmd * SamplingTime;   
	command_count_now++;
	motion_state = 1;
	if(command_count_now > command_count){
		if(motion.Parameter.MotionType == 1){
			motion.Mode.Testcount--;
		}
		else if(motion.Parameter.MotionType == 2){
			motion.Mode.Testcount--;
		}
		else if (motion.Parameter.MotionType == 3){
			motion.Parameter.MotionType = 2; 
			motion.Parameter.PreType = 3;
		}
		else if(motion.Parameter.MotionType == 4){
			motion.Parameter.MotionType = 1; 
			motion.Parameter.PreType = 4;
		}
		else if (motion.Parameter.MotionType == 5){
			motion.Parameter.MotionType = 6;
			motion.Parameter.PreType = 5;
		}
		else if (motion.Parameter.MotionType == 6){
			motion.Parameter.MotionType = 7;
		}
		else if (motion.Parameter.MotionType == 7){
			motion.Parameter.MotionType = 2;
		}

		if(motion.Mode.Testcount == 0){
			motion_state = 2;//stop tracking
		}
		command_count_now = 0;
	}

}
void MyThread::Control_Feedback()
{//回授控制
	ie = ie + (mydata.MotorData.VelCmd - mydata.MotorData.Vel) * SamplingTime;
	mydata.MotorData.TorCtrl = motion.Controller.Ploop.P_gain * (mydata.MotorData.PosCmd - mydata.MotorData.Pos)+
							   motion.Controller.Vloop.P_gain * (mydata.MotorData.VelCmd - mydata.MotorData.Vel)+
							   motion.Controller.Vloop.I_gain * ie+
							   mydata.MotorData.AccCmd * 0.0113;

}
void MyThread::InitialPos(TMRINT *pstINTSource){//位置初始化
	mydata.MotorData.PosCmd = 0;
	mydata.MotorData.VelCmd = 0;
	mydata.MotorData.AccCmd = 0;
	mydata.MotorData.Pos = 0;
	mydata.MotorData.Vel = 0;
	mydata.MouseData.sumx = 0;
	mydata.MouseData.sumy = 0;
	data_string = "\t0\t0\t";
	// MotionCard_Encoder();
	// Toolbox_LSF();
	// Control_Feedback();
	// MotionCard_DAC();
	count_initial++;
	if (count_initial > 1000){
		TimerFlag = 2;
		if(motion.Mode.Testcount == 0){//連續測試使用，尚未加UI上
			motion.Mode.Testcount = 1;
		}
	}

}
void MyThread::Tracking(TMRINT *pstINTSource){
	MotionCard_Encoder();
	Toolbox_LSF();
	//---------------------- PTP Control ----------------------
	Command_generation(motion.Parameter.CurveType, motion.Parameter.MotionType);
	Control_Feedback();
	MotionCard_DAC();

	if (TimerFlag == 3){//馬達數據儲存內容
		// fprintf(SaveDataFile, "%lf\t%lf\t%lf\t%lf\t%lf", mydata.MotorData.Pos,mydata.MotorData.PosCmd,mydata.MotorData.Vel,mydata.MotorData.VelCmd,mydata.MotorData.TorCtrl);
		// fprintf(SaveDataFile, "\n");
		std::string PosCmd = to_string(mydata.MotorData.PosCmd);
		std::string Pos = to_string(mydata.MotorData.Pos);
		std::string VelCmd = to_string(mydata.MotorData.VelCmd);
		std::string Vel = to_string(mydata.MotorData.Vel);
		std::string TorCtrl = to_string(mydata.MotorData.TorCtrl);
		std::string AccCmd = to_string(mydata.MotorData.AccCmd);
		std::string motordata = "\t" + Pos + "\t" + PosCmd + "\t" + Vel + "\t" + VelCmd + "\t" + TorCtrl + "\t" + AccCmd + "\t";
		log_data(motordata,"motion");
	}
	if (motion_state == 2){
		TimerFlag = 4;
	}
}
void MyThread::Timer_Stay(TMRINT *pstINTSource){
	//MotionCard_Encoder();
	//Toolbox_LSF();
	//Control_Feedback();
	mydata.MotorData.TorCtrl = 0;
	MotionCard_DAC();
	if (TimerFlag == 0 && StayCount >= 1000)
	{
		TimerFlag = 1;
		filename();
		std::cout << "---------- initial ----------" << std::endl;
		//emit R_display();
	}
	else if (TimerFlag == 2 && StayCount >= 2000)
	{
		TimerFlag = 3;
		std::cout << "---------- tracking ----------" << std::endl;
		//emit R_display();
	}
	else if (TimerFlag == 4 && StayCount >= 3000)
	{
		TimerFlag = 5;
		std::cout << "---------- tracking_end ----------" << std::endl;
		//emit R_display();
	}
	else if (TimerFlag == 5 && StayCount >= 4000)
	{
		TimerFlag = 6;
		std::cout << "---------- close card -----------" << std::endl;
		std::cout << "---------- motion end -----------" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		//emit R_display();
	}
	StayCount++;
}

//---thread--//
void MyThread::stop(){
    quit = true;
	std::cout<<"---------- thread stop ! ----------\n";
	//emit R_display();
}
void MyThread::run(){
	std::cout<<"---------- thread.run() ----------\n";
	MSG event;
	quit = false;
	int signal_emit = 0;
	//初始化運動程式
	Motion_Initialization();
	MotionCard_Servo_On();
	Toolbox_LSF_Initialization();
	while (!quit) {
		while (PeekMessage(&event, NULL, 0, 0, PM_REMOVE)) {//hwnd為NULL時 擷取目前線程，所有訊息並傳送給event，有可用訊息為1
			if (event.message == WM_QUIT) {//程式被終止時
				quit = true;
				break;
			}
			DispatchMessage(&event);
		}//研究需不需要
		while (!stopRequested) {
			checkEscapeKey();  // 检查是否按下 ESC 键
			if (stopRequested) {
				MotionCard_Servo_Off();
				MotionCard_CloseCard();
				t1.stop();
				return;  // 如果请求停止，直接返回
			}
			if (TimerFlag == 0) {
				MotionCard_ChangeTimer(Timer_Stay);
				signal_emit = 0;
			}
			else if (TimerFlag == 1) {
				MotionCard_ChangeTimer(InitialPos);
			}
			else if (TimerFlag == 2) {
				MotionCard_ChangeTimer(Timer_Stay);
			}
			else if (TimerFlag == 3) {
				MotionCard_ChangeTimer(Tracking);
				// log_data(data_string,"mouse");
			}
			else if (TimerFlag == 4) {
				MotionCard_ChangeTimer(Timer_Stay);
			}
			else if (TimerFlag == 5) {
				// end_log("mouse");
				end_log("motion");
				if(motion.Mode.continuous == 0){
					quit = true;
				}
				else if(motion.Mode.continuous == 1 && signal_emit == 0){
					// emit continuous_signal();
					signal_emit = 1;
				}
				// cmd_display();
				if(motion.Mode.Testcount == 99){
					quit = true;
				}
				else if(motion.Mode.Testcount == 5){
					Motion_Initialization();
				}
			motion.Mode.Testcount = 0;
			}
		}
	}
		end_log("motion");
		MotionCard_Servo_Off();
		MotionCard_CloseCard();	
}

void InputParams(){
	std::cout << " Please input following parameter !\n" << std::endl;
	while (true) {
		std::cout << " Input RateTorque: ";
		std::cin >> device.Motor.RateTorque;
		if (std::cin.fail()) {
			std::cin.clear(); 
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
			std::cout << " Invalid input. Please enter a numeric value for RateTorque!" << std::endl;
			continue; 
		}
		if (device.Motor.RateTorque < 0 || device.Motor.RateTorque > 47.6) {
			// Check if RateTorque is within valid range
			std::cout << " Input RateTorque out of range!" << std::endl;
			continue; 
		}
		device.Motor.RateTorque = device.Motor.RateTorque; // Adjust RateTorque if necessary
		std::cout << " -->Set RateTorque as: "<< device.Motor.RateTorque << " <--" <<std::endl;
		break; 
	}
	// Prompt user for RateSpeed
	while (true) {
		std::cout << " Input RateSpeed: ";
		std::cin >> device.Motor.RateSpeed;
		if (std::cin.fail()) {
			std::cin.clear(); 
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
			std::cout << " Invalid input. Please enter a numeric value for RateSpeed!" << std::endl;
			continue; 
		}
		if (std::fmod(device.Motor.RateSpeed, 1.0) != 0.0) {
			// Check if RateSpeed is an integer
			std::cout << " Please input RateSpeed as an integer!" << std::endl;
			continue; 
		}
		if (device.Motor.RateSpeed < 0 || device.Motor.RateSpeed > 3000) {
			// Check if RateSpeed is within valid range
			std::cout << " Input RateSpeed out of range!" << std::endl;
			continue; 
		}
		device.Motor.RateSpeed = device.Motor.RateSpeed; // Adjust RateSpeed if necessary
		std::cout << " -->Set RateSpeed as: "<< device.Motor.RateSpeed << " <--" <<std::endl;
		break; 
	}
	std::cout << "-------------------------------------------------\n";
	// Prompt user for Smax
	while (true) {
		std::cout << " Input number of Turns(Smax): ";
		std::cin >> motion.Parameter.Turns;
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
			std::cout << " Invalid input. Please enter a numeric value for Turns!" << std::endl;
			continue;
		}
		if (motion.Parameter.Turns <= 0.0) {
			std::cout << " Turns must be greater than 0 !" << std::endl;
			continue;
		}
		motion.Parameter.Smax = motion.Parameter.Turns * CircleRad;
		std::cout << " -->Set Smax as: "<< motion.Parameter.Smax << " = " << motion.Parameter.Turns <<"*2*pi <--" <<std::endl;
		break; 
	}
	// Prompt user for Vmax
	while (true) {
		std::cout << " Input velocity (Vmax): ";
		std::cin >> motion.Parameter.Vmax;
		if (std::cin.fail()) {
			std::cin.clear(); 
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
			std::cout << " Invalid input. Please enter a numeric value for Vmax!" << std::endl;
			continue; 
		}
		if (std::fmod(motion.Parameter.Vmax, 1.0) != 0.0) {
			std::cout << " Please input Vmax as an integer!" << std::endl;
			continue; 
		}
		if (motion.Parameter.Vmax <= 0.0 || motion.Parameter.Vmax > 800) {
			std::cout << " Input Vmax out of range!" << std::endl;
			continue; 
		}
		motion.Parameter.Vmax = motion.Parameter.Vmax; 
		std::cout << " -->Set Vmax as: "<< motion.Parameter.Vmax << " <--" <<std::endl;
		break; 
	}
	// Prompt user for Amax
	while (true) {
		std::cout << " Input velocity (Amax): ";
		std::cin >> motion.Parameter.Amax;
		if (std::cin.fail()) {
			std::cin.clear(); 
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
			std::cout << " Invalid input. Please enter a numeric value for Amax!" << std::endl;
			continue; 
		}
		if (std::fmod(motion.Parameter.Amax, 1.0) != 0.0) {
			std::cout << " Please input Amax as an integer!" << std::endl;
			continue; 
		}
		if (motion.Parameter.Amax <= 0.0 || motion.Parameter.Amax > 3924) {
			std::cout << " Input Amax out of range!" << std::endl;
			continue; 
		}
		motion.Parameter.Amax = motion.Parameter.Amax; 
		std::cout << " -->Set Amax as: "<< motion.Parameter.Amax << " <--" <<std::endl;
		break; 
	}
	std::cout << "-------------------------------------------------\n";
	while (true) {
		std::cout << " Input CurveType: ";
		std::cin >> motion.Parameter.CurveType;
		if (std::cin.fail()) {
			std::cin.clear(); 
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
			std::cout << " Invalid input. Please enter a numeric value for CurveType!" << std::endl;
			continue; 
		}
		if (std::fmod(motion.Parameter.CurveType, 1.0) != 0.0) {
			std::cout << " Please input CurveType as an integer!" << std::endl;
			continue; 
		}
		if (motion.Parameter.CurveType < 1 || motion.Parameter.CurveType > 2) {
			std::cout << " Input CurveType out of range!" << std::endl;
			continue; 
		}
		motion.Parameter.CurveType = motion.Parameter.CurveType;
		std::cout << " -->Set CurveType as: "<< motion.Parameter.CurveType << " <--" <<std::endl;
		break; 
	}
	// Prompt user for MotionType
	while (true) {
		std::cout << " Input MotionType: ";
		std::cin >> motion.Parameter.MotionType;
		if (std::cin.fail()) {
			std::cin.clear(); 
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
			std::cout << " Invalid input. Please enter a numeric value for MotionType!" << std::endl;
			continue; 
		}
		if (std::fmod(motion.Parameter.MotionType, 1.0) != 0.0) {
			std::cout << " Please input MotionType as an integer!" << std::endl;
			continue; 
		}
		if (motion.Parameter.MotionType < 1 || motion.Parameter.MotionType > 2) {
			std::cout << " Input MotionType out of range!" << std::endl;
			continue; 
		}
		motion.Parameter.MotionType = motion.Parameter.MotionType;
		std::cout << " -->Set MotionType as: "<< motion.Parameter.MotionType << " <--" <<std::endl;
		break; 
	}
	std::cout << "-------------------------------------------------\n" << std::endl;
}
void esc(){
	char ch;
    std::cout << " Press ESC to exit...\n Press any key to start! " << std::endl;
    while ((ch = _getch()) == 27) {// 27 is the ASCII code for ESC1	
		t1.stop();
		std::cout << " ESC key pressed. Motion stop ..." << std::endl;
		std::exit(0); 
    }
}
void checkEscapeKey() {
    if (_kbhit()) {  // 检查是否有按键输入
        char ch = _getch();  // 获取按键
        if (ch == 27) {  // 27 是 ESC 键的 ASCII 码
            stopRequested = true;  // 设置停止请求1	stop();
            std::cout << "ESC key pressed. Motion stop ...\n" << std::endl;
            // std::exit(0);
        }
    }
}

// Function to initialize console for input/output
void initializeConsole(){
    FreeConsole(); // Detach from any existing console
    AllocConsole(); // Allocate a new console
    AttachConsole(GetCurrentProcessId()); // Attch to the current process
    freopen("CON", "w", stdout); // Redirect satdout to the console
    freopen("CON", "w", stderr); // Redirect stderr to the console
    freopen("CON", "r", stdin); // Redirect stdin to the console
}

int main(int argc, char *argv[]){// main
    initializeConsole(); // Initialize the new console window
	esc();
	std::cout << "-------------------------------------------------" << std::endl;
	std::cout << " RateTorque : 0~47.6,  RateSpeed : 0~3000;\n Smax > 0, Vmax : 0~314 rad/s, Amax : 0~3924 rad/s^2;\n CurveType : 1)S-curve, 2)T-curve;\n MotionType : 1)Forward, 2)Backward\n";
    std::cout << "-------------------------------------------------\n" << std::endl;
	while (!stopRequested) {
		checkEscapeKey();  // 检查是否按下 ESC 键
		if (stopRequested) {
			std::exit(0);
		}
		InputParams();
		motion_time_generation(motion.Parameter.Smax, motion.Parameter.Vmax, motion.Parameter.Amax, motion.Parameter.CurveType);
		Command_generation(motion.Parameter.CurveType, motion.Parameter.MotionType);
		t1.run();
	}
    std::cin.ignore(); // Ignore the newline character left in the buffer
    std::cin.get(); // Wait for the Enter key press
    return 0;
}

		








