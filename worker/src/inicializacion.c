#include <headers/inicializacion.h>

t_log* logger = NULL;

void validar_argumentos(int argc, char* argv[]){
    if(argc != 3){
        printf("Error en la cantidad de argumentos.\n");
        printf("Uso: ./worker <archivo_config> <ID_Worker>\n");
        exit(EXIT_FAILURE);
    }
}

void inicializar_worker(int argc, char* argv[]){
    validar_argumentos(argc, argv);
    leer_configuracion(argv[1]);
    logger = log_create("worker.log", "WORKER", true, configuracion->log_level);
}
