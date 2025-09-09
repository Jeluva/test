#include <headers/inicializacion.h>

t_log* logger;
int socket_servidor_query_control;
pthread_t hilo_conexiones_queryControl;
int socket_servidor_worker;

void validar_argumentos(int argc, char* argv[]){
    if(argc != 2){
        printf("Error en la cantidad de argumentos.\n");
        printf("Uso: ./master <archivo_config>\n");
        exit(EXIT_FAILURE);
    }
}

void inicializar_master(int argc, char* argv[]){
    validar_argumentos(argc, argv);
    leer_configuracion(argv[1]);
    logger = log_create("master.log", "MASTER", true, configuracion->log_level);
}
