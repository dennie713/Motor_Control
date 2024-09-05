import matplotlib.pyplot as plt
import numpy as np
import sys
import mousedata_add,  ImportData
import Cal, CFD, CFD_2, KF_v2, zero_phase_filter

# MAIN
if __name__ == "__main__":
    def process_paths(path1):
        print(f"path1: {path1}")
    if len(sys.argv) != 2:
        print("Usage: python your_script.py <path1>")
    else:
        path1 = sys.argv[1] 
        process_paths(path1)
    SamplingTime = 0.001
    # path1 = ['build/Vel1_Acc1_F_motion.txt'] #馬達資料.txt路徑
    Motordata = ImportData.ImportData1(path1)
    MotorTime, Pos, PosCmd, Vel, VelCmd, AccCmd, TorCtrl = Cal.Cal(Motordata, SamplingTime) 
    t = np.arange(0, (len(Motordata[:,0])) * SamplingTime, SamplingTime)

    # print(mouse_displacement)

    # 將資料濾波
    filtered_Pos = zero_phase_filter.zero_phase_filter(3, 17, Pos)
    filtered_PosCmd = zero_phase_filter.zero_phase_filter(3, 50, PosCmd)
    Pos = filtered_Pos
    PosCmd = filtered_PosCmd

    ## CFD 速度&加速度
    Pos_CFD_est, Vel_CFD_est, Acc_CFD_est = CFD.CFD(Pos) 
    Pos_CFD_Cmd, Vel_CFD_Cmd, Acc_CFD_Cmd = CFD.CFD(PosCmd) 

    ## KF 速度&加速度
    Pos_KF_est, Vel_KF_est, Acc_KF_est = KF_v2.KF(0.001, Pos, AccCmd)

    ##選擇估測方法
    Pos_est = Pos_CFD_est
    Vel_est = Vel_CFD_est
    Acc_est = Acc_CFD_est

    # Plot Pos&PosCmd
    plt.figure(1)
    plt.plot(t, Pos, label='Pos', linewidth=4)
    plt.plot(t, PosCmd, label='PosCmd', linewidth=2)
    plt.title("Pos")
    plt.legend()
    plt.xlabel("Time(sec)")
    plt.ylabel("rad")

    # Plot Poserr
    plt.figure(2)
    plt.plot(t, PosCmd - Pos)
    plt.title("Poserr")

    # Plot Vel and VelCmd
    plt.figure(3)
    plt.plot(t, Vel, label='Vel', linewidth=4)
    plt.plot(t, VelCmd, label='VelCmd', linewidth=2)
    plt.title("Vel")
    plt.legend()
    plt.xlabel("Time(sec)")
    plt.ylabel("rad/s")

    # Plot Velerr
    plt.figure(4)
    plt.plot(t, VelCmd - Vel)
    plt.title("Velerr")

    # Plot TorCtrl
    plt.figure(5)
    plt.plot(t, TorCtrl)
    plt.title("TorCtrl")

    # 位移比較圖
    plt.figure(10)
    displacement_motor = np.zeros(len(Pos_est))
    displacement_motor[0] = 0
    Pos_est[0] = 0
    for i in range(1, len(Pos_est)):
        displacement_motor[i] = abs(Pos_est[i]-Pos_est[i-1]) + displacement_motor[i-1]
    plt.plot(t, displacement_motor, label="Motor displacement", linewidth=4)
    plt.title("Motor displacement Comparison")
    plt.xlabel("Time (sec)")
    plt.ylabel("Displacement (rad)")
    plt.legend(loc="lower center")

    # 位置比较图
    plt.figure(11)
    plt.plot(t, Pos_est, label="Motor Position", linewidth=2)
    plt.title("Motor Position Comparison")
    plt.xlabel("Time (sec)")
    plt.ylabel("Position (rad)")
    plt.legend(loc="lower center")

    # 速度比较图
    plt.figure(12)
    plt.plot(t, Vel_est, label="Motor Velocity", linewidth=2)
    plt.title("Motor Velocity Comparison")
    plt.xlabel("Time (sec)")
    # plt.yticks(np.arange(-1000, 1000, 50))
    plt.ylabel("Velocity (rad/s)")
    plt.legend(loc="lower center")
    plt.grid()

    # 加速度比较图
    plt.figure(13)
    plt.plot(t, Acc_est, label="Motor Acceleration", linewidth=2)
    plt.title("Motor Acceleration Comparison")
    plt.xlabel("Time (sec)")
    # plt.yticks(np.arange(-100, 100, 10))
    plt.ylabel("Acceleration (rad/s^2)")
    plt.legend(loc="lower center")
    plt.grid()

    # 延遲時間比較圖
    plt.figure(15)
    plt.plot(MotorTime[0:len(MotorTime)-1], Pos_est[0:len(Pos_est)-1], label="Motor Position", linewidth=2)
    plt.title("Motor Original Time vs. Position Comparison(latency)")
    plt.xlabel("Original Time (s)")
    plt.ylabel("Position (rad)")
    plt.legend(loc="lower center")

    plt.show()
