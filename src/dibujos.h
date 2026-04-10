#ifndef DIBUJOS_H
#define DIBUJOS_H

#include <stdio.h>
#define ROJO_CHILLON "\033[1;91m"
#define ROJO "\033[0;31m"
#define VERDE "\033[0;32m"
#define AMARILLO "\033[0;33m"
#define AZUL "\033[0;34m"
#define VIOLETA "\033[0;35m"
#define CYAN "\033[0;36m"
#define GRIS "\033[0;37m"
#define COLOR_RESET "\033[0m"
#define VERDE_CHILLON "\033[1;92m"
#define AMARILLO_CHILLON "\033[1;93m"
#define AZUL_CHILLON "\033[1;94m"
#define VIOLETA_CHILLON "\033[1;95m"
#define CYAN_CHILLON "\033[1;96m"
#define GRIS_CHILLON "\033[1;97m"
#define COLOR_AMARILLO "\033[33m"
#define COLOR_VERDE "\033[32m"
#define COLOR_AZUL "\033[34m"
#define COLOR_GRIS "\033[37m"
#define COLOR_PURPLE "\e[4;33m]"
#define TIPO_AGUA 'A'
#define TIPO_FUEGO 'F'
#define TIPO_PLANTA 'P'
#define TIPO_ROCA 'R'
#define TIPO_ELECTRICO 'E'
#define TIPO_NORMAL 'N'
#define TIPO_LUCHA 'L'

void pokeball_3();
void pokeball_2();
void print_pokeball();
void snorlax();
void volteon();
void bulbassaur();
void sableye();
void cargar_pokedex_animacion();
void animacion_pokeball();

#endif