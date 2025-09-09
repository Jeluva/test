#ifndef HEADERS_ESTRUCTURAS_H_
#define HEADERS_ESTRUCTURAS_H_

#include <utils/utils.h>



// Estructuras de datos

/**
 * Estructura que representa la configuracion del proceso master.
 * Contiene el puerto de escucha del servidor, el algoritmo de planificacion,
 * el tiempo de aging y el nivel de logueo.
 * 
 * puerto_escucha: Puerto en el que el master escucha conexiones.
 * algoritmo_planificacion: Algoritmo de planificacion a utilizar.
 * tiempo_aging: Tiempo de aging para el algoritmo de planificacion.
 * log_level: Nivel de logueo.
 */
typedef struct CONFIGURACION{
    char* puerto_escucha;
    char* algoritmo_planificacion;
    char* tiempo_aging;
    t_log_level log_level;
} t_configuracion;



// Variables globales
extern t_log* logger; // Logger del proceso master.
extern t_configuracion* configuracion; // Configuracion del proceso master.

extern int socket_servidor_query_control;
extern int socket_servidor_worker;

extern pthread_t hilo_conexiones_queryControl;
extern pthread_t hilo_conexiones_worker;








#endif /* HEADERS_ESTRUCTURAS_H_ */
