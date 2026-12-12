/*
 * ExploraHex.h
 * Programa principal del inspector hexadecimal: inclusiones, códigos de
 * salida y textos de ayuda.
 */
#ifndef EXPLORAHEX_H
#define EXPLORAHEX_H

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include <sslib/SSLib.h>

#include "InspectorHex.h"

// Códigos de salida (terminación) del programa
enum CodigoSalida {
	kSalidaOk = 0,
	kPocosArgumentos = 1,
	kDemasiadosArgumentos = 2,
	kCeldaIncorrecta = 3,
	kFilaIncorrecta = 4,
	kSinVariableAAComm = 5,
	kFalloFichero = 6
};

#define AYUDA "Forma de uso: PrA fichero bytesCelda (1, 2, 4 u 8) bytesFila (8, 16 o 32) [test]\n"

// Carpeta de los ficheros de prueba, relativa al valor de la variable de entorno AAComm
#define DIR_PRUEBAS "..\\_utils\\_docs\\P1\\"

#endif
