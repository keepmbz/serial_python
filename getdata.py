import serial
from comtypes import CLSCTX_ALL
from pycaw.pycaw import AudioUtilities, IAudioEndpointVolume
import serial

# 获取扬声器音量对象
device = AudioUtilities.GetSpeakers()
# 新版直接拿音量对象！！不用Activate
volume = device.EndpointVolume

ser = serial.Serial("COM5", 115200,timeout=0.1, inter_byte_timeout=0.01)

old_value = volume.GetMasterVolumeLevelScalar()
ser.write(bytes([int(old_value*100)]))
while True:
    data = ser.read()
    if data:
        volume.SetMasterVolumeLevelScalar(data[0]/100, None)
        print(data[0])   