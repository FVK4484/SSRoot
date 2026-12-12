/*
 * TiposHex.h
 * Tipos de datos del inspector hexadecimal.
 */
#ifndef TIPOSHEX_H
#define TIPOSHEX_H

#include <stdint.h>

/* Una celda de 1, 2, 4 u 8 bytes. Los mismos bits se pueden leer byte a byte
   o como un entero sin signo de 16, 32 o 64 bits (uniones, práctica 2). */
typedef union {
	uint64_t u64;		// octetos 0 a 7
	uint32_t u32;		// octetos 0 a 3
	uint16_t u16;		// octetos 0 y 1
	uint8_t  octeto[8];	// uno a uno
} Celda_u;

/* Datos de lo último que se ha mostrado. Al terminar, el programa muestra
   también esta estructura, byte a byte, como comprobación. */
typedef struct {
	uint16_t anchoFila;	// bytes por fila
	char     fuente;	// 'F': fichero, 'B': bloque de memoria
	uint32_t total;		// bytes mostrados
	uint8_t  tamCelda;	// bytes por celda
	uint32_t filas;		// filas mostradas
} Informe_t;

#endif
