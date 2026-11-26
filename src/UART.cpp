#include "UART.h"
#include "IGS_TelemetryData.h"

void UARTReader::UartParseCMD(byte *b, char *command, float *value, bool* cycle_end) {
     if (*b == 0xFF) {
    _parserstate = CommandRead;
    command_index = 0;
    data_index = 0;
    data_length = 0;
    *cycle_end = false;
    return;
  }

  switch (_parserstate) {

    case Idle:
      break;

      case CommandRead:
      command[command_index++] = *b;

          if (command_index == 5) { 
            command[5] = '\0';
            _parserstate = DataLength;
          }
      break;

    case DataLength:
      data_length = *b;

      if (data_length > MAX_DATA_LEN) {
        resetParser();
        break;
      }

      if (data_length == 0) {
        _parserstate = EndByte;
      } else {
        data_index = 0;
        _parserstate = Data;
      }
      break;

    case Data:
      data_arr[data_index] = *b;
      data_index++;

      if (data_index >= data_length) {
        _parserstate = EndByte;
      }
      break;

    case EndByte:
      if (*b == 0xF0) {
        memcpy(value, data_arr, 4);
        *cycle_end = true;
      }

      resetParser();
      break;
  }
}

void UARTReader::resetParser(){
    command_index = 0;
    data_index = 0;
    data_length = 0;
}

bool UARTReader::UartParse(byte data) {
  if(data == 0xFF) { _radioparserstate = StartByte; }

  switch (_radioparserstate)
  {
    case StartByte:
      _radioparserstate = DataTypeByte;
      break;

      case DataTypeByte:
        arr_DataTypeByte[DataTypeByte_indx] = data;
        DataTypeByte_indx++;
        if(DataTypeByte_indx > 1) {
          _radioparserstate = TypeByte;
        }
      break;
    
      case TypeByte:
        TypeByte_byte = data;
        _radioparserstate = LenghtByte;
      break;

      case LenghtByte:
        DataByteLength = (int)data;
        _radioparserstate = DataByte;
      break;

      case DataByte:

      Data_Content[Data_Content_indx] = data;
      Data_Content_indx++;

      if(DataByteLength == Data_Content_indx){
        _radioparserstate = R_EndByte;
      }

        
      break;

      case R_EndByte:
        if(data == 0xF0){
          _radioparserstate = StopProcess;
          DataTypeByte_indx = 0;
          DataByteLength = 0;
          Data_Content_indx = 0;
          return 1;
        }
        else {
          _radioparserstate = StopProcess;
          DataTypeByte_indx = 0;
          DataByteLength = 0;
          Data_Content_indx = 0;
          return 1;
        }
      break;
  }

  return 0;
}

template<typename Target>
bool ConvertContent_(Target target, byte *Content, char _TypeByte) {

  if(target == NULL) {
    return 0;
  }

  switch (_TypeByte)
  {
    case 'i':
      memcpy(target, Content, sizeof(int));
      return 1;
      break;
    
      case 'f':
      memcpy(target, Content, sizeof(float));
      return 1;
      break;

    case 'd':
      memcpy(target, Content, sizeof(double));
      return 1;
      break;


    default: return 0; break;
  }

}

bool UARTReader::ConvertContent(int *i_Target, byte *Content, char _TypeByte) { 
  bool result = ConvertContent_(i_Target, Content, _TypeByte);
  return result;
}

bool UARTReader::ConvertContent(float *d_Target, byte *Content, char _TypeByte) { 
  bool result = ConvertContent_(d_Target, Content, _TypeByte);
  return result;
}

int UARTReader::SolveDecodedData(size_t myActionsLength) {

  int index = 0;

  if(myActionsLength <= 0){
    return -1;
  }

  for(int i = 0; i < myActionsLength; i++) {
      if(strcmp(arr_DataTypeByte, &myActions->key[i])){
        ConvertContent(&myActions->target[i], Data_Content, char(TypeByte_byte));
        return i;
      }

    }
    return -1;
}

const UARTReader::float_Actions UARTReader::myActions [] = {

    {"AL", &Altitude},
    {"PR", &Pressure},
    {"TE", &Temperature},
    {"LT", &Latitude},
    {"LG", &Longitude},
    {"GX", &MPU_GyroData.GX},
    {"GY", &MPU_GyroData.GY},
    {"GZ", &MPU_GyroData.GZ},
    {"AX", &MPU_AccelData.AX},
    {"AY", &MPU_AccelData.AY},
    {"AZ", &MPU_AccelData.AZ},
    {"VO", &Voltage},
    {"CU", &Current},
    {"MR", &RGB_EX_Data_mean.RED_Channel},
    {"MB", &RGB_EX_Data_mean.BLUE_Channel},
    {"MG", &RGB_EX_Data_mean.GREEN_Channel},
    {"ST", &Sats}

};

const size_t UARTReader::myActionsLength = sizeof(myActions) / sizeof(float_Actions);