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
    configuracion->log_level = log_level_from_string(config_get_string_value(config, "LOG_LEVEL"));

    if (chequear_validez_configuracion(logger_debug) == false) {
        free(configuracion->ip_master);
        free(configuracion->puerto_master);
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
    if (configuracion->log_level < LOG_LEVEL_TRACE || configuracion->log_level > LOG_LEVEL_ERROR) {
        log_error(logger_debug, "El nivel de logueo es invalido");
        return false;
    }
    return true;
}

t_log* crear_logger_debug() {
    return log_create("query_control_debug.log", "query_control", true, LOG_LEVEL_ERROR);
}