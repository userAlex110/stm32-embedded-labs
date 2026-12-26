#include <stdint.h>
#include <assert.h>
#include <string.h>
typedef int I2C_HandleTypeDef;
typedef int UART_HandleTypeDef;
typedef enum {HAL_OK, HAL_ERROR, HAL_BUSY, HAL_TIMEOUT} HAL_StatusTypeDef;
static char line_out[64];
static int cmd, fail;
static uint16_t value;
static void HAL_Delay(int n){ assert(n==50); }
static HAL_StatusTypeDef HAL_I2C_Master_Transmit(int *b,int a,uint8_t *p,int n,int t){
    assert(a==128 && n==1 && t==300);
    cmd=*p;
    return fail==1?HAL_BUSY:HAL_OK;
}
static HAL_StatusTypeDef HAL_I2C_Master_Receive(int *b,int a,uint8_t *p,int n,int t){
    assert(a==128 && n==2 && t==300 && (cmd==0xe5 || cmd==0xe3));
    p[0]=value>>8; p[1]=value&255;
    return fail==2?HAL_TIMEOUT:HAL_OK;
}
static HAL_StatusTypeDef HAL_UART_Transmit(int *u,uint8_t *p,int n,int t){
    assert(n>0 && n<64);
    memcpy(line_out,p,n); line_out[n]=0;
    return fail==3?HAL_ERROR:HAL_OK;
}
