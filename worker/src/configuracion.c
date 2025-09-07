#include <headers/configuracion.h>

t_configuracion* configuracion = NULL;

void leer_configuracion(char* path_config) {
    t_log* logger_debug = crear_logger_debug();
    t_config* config = config_create(path_config);
    if (config == NULL) {
        log_error(logger_debug, "No se pudo leer el archivo de configuracion en la ruta: %s", path_config);
        return;
    }
    if (chequear_configuracion(config, logger_debug) == false) {
        config_destroy(config);
        return;
    }
    configuracion = malloc(sizeof(t_configuracion));
    if (configuracion == NULL) {
        log_error(logger_debug, "Error al asignar memoria para la configuracion");
        config_destroy(config);
        return;
    }

    configuracion->ip_master = strdup(config_get_string_value(config, "IP_MASTER"));
    configuracion->puerto_master = strdup(config_get_string_value(config, "PUERTO_MASTER"));
    configuracion->ip_storage = strdup(config_get_string_value(config, "IP_STORAGE"));
    configuracion->puerto_storage = strdup(config_get_string_value(config, "PUERTO_STORAGE"));
    configuracion->tam_memoria = strdup(config_get_string_value(config, "TAM_MEMORIA"));
    configuracion->retardo_memoria = strdup(config_get_string_value(config, "RETARDO_MEMORIA"));
    configuracion->algoritmo_reemplazo = strdup(config_get_string_value(config, "ALGORITMO_REEMPLAZO"));
    configuracion->path_scripts = strdup(config_get_string_value(config, "PATH_SCRIPTS"));
    configuracion->log_level = log_level_from_string(config_get_string_value(config, "LOG_LEVEL"));

    if (chequear_validez_configuracion(logger_debug) == false) {
        free(configuracion->ip_master);
        free(configuracion->puerto_master);
        free(configuracion->ip_storage);
        free(configuracion->puerto_storage);
        free(configuracion->tam_memoria);
        free(configuracion->retardo_memoria);
        free(configuracion->algoritmo_reemplazo);
        free(configuracion->path_scripts);
        free(configuracion);
        configuracion = NULL;
        config_destroy(config);
        return;
    }

    config_destroy(config);
}

bool chequear_configuracion(t_config* config, t_log* logger_debug) {
    if (config_has_property(config, "IP_MASTER") == false) {
        log_error(logger_debug, "No se encontro la propiedad IP_MASTER en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "PUERTO_MASTER") == false) {
        log_error(logger_debug, "No se encontro la propiedad PUERTO_MASTER en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "IP_STORAGE") == false) {
        log_error(logger_debug, "No se encontro la propiedad IP_STORAGE en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "PUERTO_STORAGE") == false) {
        log_error(logger_debug, "No se encontro la propiedad PUERTO_STORAGE en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "TAM_MEMORIA") == false) {
        log_error(logger_debug, "No se encontro la propiedad TAM_MEMORIA en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "RETARDO_MEMORIA") == false) {
        log_error(logger_debug, "No se encontro la propiedad RETARDO_MEMORIA en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "ALGORITMO_REEMPLAZO") == false) {
        log_error(logger_debug, "No se encontro la propiedad ALGORITMO_REEMPLAZO en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "PATH_SCRIPTS") == false) {
        log_error(logger_debug, "No se encontro la propiedad PATH_SCRIPTS en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "LOG_LEVEL") == false) {
        log_error(logger_debug, "No se encontro la propiedad LOG_LEVEL en el archivo de configuracion");
        return false;
    }
    return true;
}

bool chequear_validez_configuracion(t_log* logger_debug) {
    if (configuracion->ip_master == NULL || strlen(configuracion->ip_master) == 0) {
        log_error(logger_debug, "La IP del master no puede ser nula o vacia");
        return false;
    }
    if (configuracion->puerto_master == NULL || strlen(configuracion->puerto_master) == 0) {
        log_error(logger_debug, "El puerto del master no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->ip_storage == NULL || strlen(configuracion->ip_storage) == 0) {
        log_error(logger_debug, "La IP del storage no puede ser nula o vacia");
        return false;
    }
    if (configuracion->puerto_storage == NULL || strlen(configuracion->puerto_storage) == 0) {
        log_error(logger_debug, "El puerto del storage no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->tam_memoria == NULL || strlen(configuracion->tam_memoria) == 0) {
        log_error(logger_debug, "El tamaño de memoria no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->retardo_memoria == NULL || strlen(configuracion->retardo_memoria) == 0) {
        log_error(logger_debug, "El retardo de memoria no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->algoritmo_reemplazo == NULL || strlen(configuracion->algoritmo_reemplazo) == 0) {
        log_error(logger_debug, "El algoritmo de reemplazo no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->path_scripts == NULL || strlen(configuracion->path_scripts) == 0) {
        log_error(logger_debug, "El path de scripts no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->log_level < LOG_LEVEL_TRACE || configuracion->log_level > LOG_LEVEL_ERROR) {
        log_error(logger_debug, "El nivel de logueo es invalido");
        return false;
    }
    return true;
}

t_log* crear_logger_debug() {
    return log_create("worker_debug.log", "worker", true, LOG_LEVEL_ERROR);
}
