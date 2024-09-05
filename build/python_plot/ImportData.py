import numpy as np

def ImportData(path1) :
    for i in range (len(path1)):
        #Motordata
        Motordata = []
        with open(path1[i], 'r')as f:
            # Motordata = f.read()
            lines = f.readlines()
            for line in lines:
                line = line.split()
                Motordata.append(line) #馬達資料
        Motordata = np.array(Motordata)    
    return Motordata

def ImportData1(path1) :
    #Motordata
    Motordata = []
    with open(path1, 'r')as f:
        # Motordata = f.read()
        lines = f.readlines()
        for line in lines:
            line = line.split()
            Motordata.append(line) #馬達資料
    Motordata = np.array(Motordata)    
    return Motordata

