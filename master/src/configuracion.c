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

    configuracion->puerto_escucha = strdup(config_get_string_value(config, "PUERTO_ESCUCHA"));
    configuracion->algoritmo_planificacion = strdup(config_get_string_value(config, "ALGORITMO_PLANIFICACION"));
    configuracion->tiempo_aging = strdup(config_get_string_value(config, "TIEMPO_AGING"));
    configuracion->log_level = log_level_from_string(config_get_string_value(config, "LOG_LEVEL"));

    if (chequear_validez_configuracion(logger_debug) == false) {
        free(configuracion->puerto_escucha);
        free(configuracion->algoritmo_planificacion);
        free(configuracion->tiempo_aging);
        free(configuracion);
        configuracion = NULL;
        config_destroy(config);
        return;
    }

    config_destroy(config);
}

bool chequear_configuracion(t_config* config, t_log* logger_debug) {
    if (config_has_property(config, "PUERTO_ESCUCHA") == false) {
        log_error(logger_debug, "No se encontro la propiedad PUERTO_ESCUCHA en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "ALGORITMO_PLANIFICACION") == false) {
        log_error(logger_debug, "No se encontro la propiedad ALGORITMO_PLANIFICACION en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "TIEMPO_AGING") == false) {
        log_error(logger_debug, "No se encontro la propiedad TIEMPO_AGING en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "LOG_LEVEL") == false) {
        log_error(logger_debug, "No se encontro la propiedad LOG_LEVEL en el archivo de configuracion");
        return false;
    }
    return true;
}

bool chequear_validez_configuracion(t_log* logger_debug) {
    if (configuracion->puerto_escucha == NULL || strlen(configuracion->puerto_escucha) == 0) {
        log_error(logger_debug, "El puerto de escucha no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->algoritmo_planificacion == NULL || strlen(configuracion->algoritmo_planificacion) == 0) {
        log_error(logger_debug, "El algoritmo de planificacion no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->tiempo_aging == NULL || strlen(configuracion->tiempo_aging) == 0) {
        log_error(logger_debug, "El tiempo de aging no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->log_level < LOG_LEVEL_TRACE || configuracion->log_level > LOG_LEVEL_ERROR) {
        log_error(logger_debug, "El nivel de logueo es invalido");
        return false;
    }
    return true;
}

t_log* crear_logger_debug() {
    return log_create("master_debug.log", "master", true, LOG_LEVEL_ERROR);
}
