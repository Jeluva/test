#ifndef HEADERS_CONEXIONES_H_
#define HEADERS_CONEXIONES_H_

#include <headers/conexiones.h>
#include <utils/utils.h>
#include "inicializacion.h"
#include <headers/estructuras.h>
#include <headers/configuracion.h>
#include <headers/inicializacion.h>

// Funciones de configuración

/**
 * @brief Lee y carga la configuración del proceso master desde un archivo.
 * @param path_config Ruta al archivo de configuración.
 * @return Puntero a la estructura de configuración cargada o NULL en caso de error.
 */
void leer_configuracion(char* path_config);

/**
 * @brief Verifica que todas las propiedades requeridas estén presentes en el archivo de configuración.
 * @param config Estructura de configuración de commons a verificar.
 * @param logger_debug Logger para registrar errores.
 * @return true si todas las propiedades están presentes, false en caso contrario.
 */
bool chequear_configuracion(t_config* config, t_log* logger_debug);

/**
 * @brief Valida que los valores de configuración cargados sean válidos.
 * @param configuracion Estructura de configuración a validar.
 * @param logger_debug Logger para registrar errores.
 * @return true si la configuración es válida, false en caso contrario.
 */
bool chequear_validez_configuracion(t_log* logger_debug);

/**
 * @brief Crea un logger para mensajes de depuración.
 * @return Puntero al logger creado.
 */
t_log* crear_logger_debug();


void crear_servidor_para_queryControl();

void crear_servidor_para_worker();

void funcion_hilo_conexiones_queryControl(void *arg);


void armar_estructura_queryControl(Paquete* paquete_queryControl, int socket_queryControl);

int obtener_id_qc_unico();


#endif /* HEADERS_CONFIGURACION_H_ */
