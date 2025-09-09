#include "headers/conexiones.h"


void crear_servidor_para_queryControl(){
    socket_servidor_query_control = iniciar_servidor(logger, configuracion->puerto_escucha);
    if(socket_servidor_query_control > 0){
        log_error(logger, "Error al crear el servidor para IO en el puerto %s", configuracion->puerto_escucha);
        exit(EXIT_FAILURE);
    }
    log_info(logger,"Servidor para Query Control creado en el puerto %s", configuracion->puerto_escucha);
}


void iniciar_hilo_conexiones_queryControl() {
    pthread_create(&hilo_conexiones_queryControl, NULL, (void*)funcion_hilo_conexiones_queryControl, NULL);
    pthread_detach(hilo_conexiones_queryControl);
}


void funcion_hilo_conexiones_queryControl(void *arg) {
    while(1){
        int socket_cliente_queryControl = esperar_cliente(socket_servidor_query_control, logger);

        Paquete* paquete = recibir_datos(socket_cliente_queryControl, logger);
        if (paquete != NULL) {
            armar_estructura_queryControl(paquete,socket_cliente_queryControl);
            free(paquete);
        }else{
            log_error(logger, "Error al recibir datos del QueryControl en socket %d", socket_cliente_queryControl);
            close(socket_cliente_queryControl);
            continue;
        }
        
    }
    return;
}

typedef struct QUERY_CONTROL{
    int id;
    int prioridad;
    char* contenido;
    int socket_qc;
} t_query_control;


void armar_estructura_queryControl(Paquete* paquete_queryControl, int socket_queryControl){
    t_query_control* nueva_query = malloc(sizeof(t_query_control));
    if (nueva_query == NULL) {
        log_error(logger, "Error al reservar memoria para nueva query");
        return;
    }

    nueva_query->id = obtener_id_qc_unico();  // asigna ID único
    nueva_query->prioridad = *(int*)paquete_queryControl->campos[0].dato; // primer campo = prioridad
    nueva_query->contenido = strdup((char*)paquete_queryControl->campos[1].dato); // segundo campo = contenido
    nueva_query->socket_qc = socket_queryControl;

}




int id_queryControl_global = 0;
pthread_mutex_t mutex_id_qc;

int obtener_id_qc_unico() {
    pthread_mutex_lock(&mutex_id_qc);
    int id = id_queryControl_global++;
    pthread_mutex_unlock(&mutex_id_qc);
    return id;
}