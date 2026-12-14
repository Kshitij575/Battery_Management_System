#include<driver/i2c.h>
#include<Arduino.h>

int ledPin = 2;     //Onboard led 

void setup() {
  pinMode(ledPin, OUTPUT);

 
  i2c_config_t conf{};
  conf.mode = I2C_MODE_SLAVE;
  conf.sda_io_num = 21;                   //SDA pin on esp
  conf.scl_io_num = 22;                   //SCL pin on esp

  conf.slave.slave_addr = 0x25;           //7bit slave address

  i2c_param_config(I2C_NUM_0, &conf);
  i2c_driver_install(I2C_NUM_0, I2C_MODE_SLAVE, 256, 256, 0);   //256 bytes each for rx and tx ring buffer

   Serial.begin(115200);                //serial transmission begin with this baudrate
}

void loop() {
  uint8_t rx_buffer = 0;

  int len = i2c_slave_read_buffer(I2C_NUM_0, &rx_buffer, 1,0);      //putting recieved data in rx buffer
  if(len>0){
    Serial.printf("RX: %c\n", rx_buffer);
    if(rx_buffer=='1'){
      
      digitalWrite(ledPin,HIGH);
      char msg[]="led on";
      i2c_slave_write_buffer(I2C_NUM_0, (uint8_t*)&msg, sizeof(msg)-1,0); //giving back status of led to stm
    }
    else if(rx_buffer=='0'){
      digitalWrite(ledPin,LOW);
      char msg[]="led off";
      i2c_slave_write_buffer(I2C_NUM_0, (uint8_t*)&msg, sizeof(msg)-1, 0);  //giving back status of led
    }
  }
}
