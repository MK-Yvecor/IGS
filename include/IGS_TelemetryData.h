struct GyroData{
    float GX;
    float GY;
    float GZ;
};
    
struct AccelData {
    float AX;
    float AY;
    float AZ;  
};

struct EX_Data{
    float RED_Channel;
    float GREEN_Channel;
    float BLUE_Channel;
};


GyroData MPU_GyroData;
AccelData MPU_AccelData;
EX_Data RGB_EX_Data;
EX_Data RGB_EX_Data_mean;

float Altitude;
float Latitude;
float Longitude;

float _ex_final_r[4];
float _ex_final_g[4];
float _ex_final_b[4];

float Sats;

float Pressure;
float Temperature;

float Voltage;
float Current;
