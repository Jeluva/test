#ifndef HEADERS_ESTRUCTURAS_H_
#define HEADERS_ESTRUCTURAS_H_

#include <utils/utils.h>



// Estructuras de datos

/**
 * Estructura que representa la configuracion del proceso worker.
 * Contiene la IP y puerto del master y storage, configuracion de memoria,
 * algoritmo de reemplazo, path de scripts y nivel de logueo.
 * 
 * ip_master: IP del proceso master.
 * puerto_master: Puerto del proceso master.
 * ip_storage: IP del proceso storage.
 * puerto_storage: Puerto del proceso storage.
 * tam_memoria: Tamaño de memoria disponible.
 * retardo_memoria: Retardo de acceso a memoria.
 * algoritmo_reemplazo: Algoritmo de reemplazo de memoria.
 * path_scripts: Path donde se encuentran los scripts.
 * log_level: Nivel de logueo.
 */
typedef struct CONFIGURACION{
    char* ip_master;
    char* puerto_master;
    char* ip_storage;
    char* puerto_storage;
    char* tam_memoria;
    char* retardo_memoria;
    char* algoritmo_reemplazo;
    char* path_scripts;
    t_log_level log_level;
} t_configuracion;



// Variables globales
extern t_log* logger; // Logger del proceso worker.
extern t_configuracion* configuracion; // Configuracion del proceso worker.









#endif /* HEADERS_ESTRUCTURAS_H_ */
