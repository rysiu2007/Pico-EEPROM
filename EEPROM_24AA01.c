#include <stdio.h>
#include "pico/stdlib.h"
#define I2C_PORT i2c1

uint SDA,SCL;
int ReadCurrent24AA01(uint8_t *dataOut, size_t size){
    return i2c_read_blocking(I2C_PORT,0x50,dataOut,size,false);
}
int ReadRandom24AA01(uint8_t address, uint8_t *dataOut, size_t size){
    if(i2c_write_blocking(I2C_PORT,0x50,&address,1,true)<0) return -1;
    return ReadCurrent24AA01(dataOut,size);
}
int WritePage24AA01(uint8_t address, uint8_t *dataIn,size_t size){
    uint8_t *data = (uint8_t*)malloc(size+1);
    //uint8_t data[2];
    //data[0] = 0b10100000+(block<<1);
    data[0] = address;
    for (int i = 0; i < size; i++)
        data[i+1]=dataIn[i];
   // data[2] = 0b10100000;
    int ret = i2c_write_blocking(I2C_PORT,0x50,data,size+1,false);
    free((void*)data);
    return ret;
}
int Write24AA01(uint8_t address, uint8_t *dataIn, size_t size){
    if(size>128 || address+size>128) return -1;

    int i;
    for (i = 0; i < size; i+=8)
    {
        if(WritePage24AA01(address+i,dataIn+i,8)<0){
            return -1;
        }
       // while(!WritePage24AA01(0,0,0));
        sleep_ms(10);
    }
    i-=8;
    int ret = WritePage24AA01(address+i,dataIn+i,size-i);
  //  while(!WritePage24AA01(0,0,0));
    return ret;
    
}

void init24AA01(uint8_t pin_SDA,uint8_t pin_SCL){
    SDA = pin_SDA; SCL = pin_SCL;
    gpio_init(SDA);
    gpio_init(SCL);
    gpio_set_function(SDA, GPIO_FUNC_I2C);
    gpio_set_function(SCL, GPIO_FUNC_I2C);
    gpio_pull_up(SDA);
    gpio_pull_up(SCL);
    i2c_init(I2C_PORT, 100 * 1000);
}