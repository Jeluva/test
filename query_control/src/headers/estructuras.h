#ifndef HEADERS_ESTRUCTURAS_H_
#define HEADERS_ESTRUCTURAS_H_

#include <utils/utils.h>



// Estructuras de datos

/**
 * Estructura que representa la configuracion del proceso query_control.
 * Contiene la IP y puerto del proceso master al cual se debe conectar,
 * y el nivel de logueo.
 * 
 * ip_master: IP del proceso master.
 * puerto_master: Puerto del proceso master.
 * log_level: Nivel de logueo.
 */
typedef struct CONFIGURACION{
    char* ip_master;
    char* puerto_master;
    t_log_level log_level;
} t_configuracion;



// Variables globales
extern t_log* logger; // Logger del proceso query_control.
extern t_configuracion* configuracion; // Configuracion del proceso query_control.









#endif /* HEADERS_ESTRUCTURAS_H_ */