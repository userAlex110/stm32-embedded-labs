#include "../si7006.c"
int main(void){
    int b=0,u=0;
    assert(sensor_reset(&b)==HAL_OK && cmd==0xfe);
    value=0x8003;
    assert(sample_once(&b,&u)==HAL_OK);
    assert(!strcmp(line_out,"RH=56% T=41.01 C\r\n"));
    value=0;
    assert(sample_once(&b,&u)==HAL_OK);
    assert(strstr(line_out,"-46.85"));
    fail=1; assert(sample_once(&b,&u)==HAL_BUSY);
    fail=2; assert(sample_once(&b,&u)==HAL_TIMEOUT);
    fail=3; assert(sample_once(&b,&u)==HAL_ERROR);
    puts("PASS: reset, byte order, signed temperature, I2C busy/timeout, UART error");
}
