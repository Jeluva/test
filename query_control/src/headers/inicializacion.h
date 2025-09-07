#ifndef HEADERS_INICIALIZACION_H_
#define HEADERS_INICIALIZACION_H_

#include <headers/estructuras.h>
#include <headers/configuracion.h>

/**
 * @brief Valida la cantidad de argumentos pasados al programa.
 * @param argc Cantidad de argumentos.
 * @param argv Arreglo de argumentos.
 * Si la cantidad de argumentos es incorrecta, imprime un mensaje de error y termina el programa.
 */
void validar_argumentos(int argc, char* argv[]);

/**
 * @brief Inicializa el proceso query_control.
 * @param argc Cantidad de argumentos.
 * @param argv Arreglo de argumentos.
 * Valida los argumentos, lee la configuración desde el archivo especificado
 * y crea el logger para el proceso.
 */
void inicializar_query_control(int argc, char* argv[]);

#endif /* HEADERS_INICIALIZACION_H_ */