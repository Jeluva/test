#include "headers/conexiones.h"


void crear_servidor_para_queryControl(){
    socket_servidor_query_control = iniciar_servidor(logger, configuracion->puerto_escucha);
    if(socket_servidor_query_control > 0){
        log_error(logger, "Error al crear el servidor para IO en el puerto %s", configuracion->puerto_escucha);
        exit(EXIT_FAILURE);
    }
    log_info(logger,"Servidor para Query Control creado en el puerto %s", configuracion->puerto_escucha);

}