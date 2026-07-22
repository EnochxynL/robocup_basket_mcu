#ifndef CRT_OPS_H
#define CRT_OPS_H

#include <stdint.h>

extern float pos_x;
extern float pos_y;
extern float zangle;
extern float xangle;
extern float yangle;
extern float w_z;

void Data_Analyse(uint8_t rec);
void UART6_RxCallback(uint8_t *Buffer, uint16_t Length);
void ops_uart6_init(void);

#endif // CRT_OPS_H
