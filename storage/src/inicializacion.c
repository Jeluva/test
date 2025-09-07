#include <headers/inicializacion.h>

t_log* logger = NULL;

void validar_argumentos(int argc, char* argv[]){
    if(argc != 2){
        printf("Error en la cantidad de argumentos.\n");
        printf("Uso: ./storage <archivo_config>\n");
        exit(EXIT_FAILURE);
    }
}

void inicializar_storage(int argc, char* argv[]){
    validar_argumentos(argc, argv);
    leer_configuracion(argv[1]);
    logger = log_create("storage.log", "STORAGE", true, configuracion->log_level);
}
