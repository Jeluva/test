#include <headers/inicializacion.h>

t_log* logger = NULL;

void validar_argumentos(int argc, char* argv[]){
    if(argc != 4){
        printf("Error en la cantidad de argumentos.\n");
        printf("Uso: ./query_control <archivo_config> <archivo_query> <prioridad>\n");
        exit(EXIT_FAILURE);
    }
}

void inicializar_query_control(int argc, char* argv[]){
    validar_argumentos(argc, argv);
    leer_configuracion(argv[1]);
    logger = log_create("query_control.log", "QUERY_CONTROL", true, configuracion->log_level);
}