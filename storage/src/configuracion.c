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
    configuracion->fresh_start = strdup(config_get_string_value(config, "FRESH_START"));
    configuracion->punto_montaje = strdup(config_get_string_value(config, "PUNTO_MONTAJE"));
    configuracion->retardo_operacion = strdup(config_get_string_value(config, "RETARDO_OPERACION"));
    configuracion->retardo_acceso_bloque = strdup(config_get_string_value(config, "RETARDO_ACCESO_BLOQUE"));
    configuracion->log_level = log_level_from_string(config_get_string_value(config, "LOG_LEVEL"));

    if (chequear_validez_configuracion(logger_debug) == false) {
        free(configuracion->puerto_escucha);
        free(configuracion->fresh_start);
        free(configuracion->punto_montaje);
        free(configuracion->retardo_operacion);
        free(configuracion->retardo_acceso_bloque);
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
    if (config_has_property(config, "FRESH_START") == false) {
        log_error(logger_debug, "No se encontro la propiedad FRESH_START en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "PUNTO_MONTAJE") == false) {
        log_error(logger_debug, "No se encontro la propiedad PUNTO_MONTAJE en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "RETARDO_OPERACION") == false) {
        log_error(logger_debug, "No se encontro la propiedad RETARDO_OPERACION en el archivo de configuracion");
        return false;
    }
    if (config_has_property(config, "RETARDO_ACCESO_BLOQUE") == false) {
        log_error(logger_debug, "No se encontro la propiedad RETARDO_ACCESO_BLOQUE en el archivo de configuracion");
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
    if (configuracion->fresh_start == NULL || strlen(configuracion->fresh_start) == 0) {
        log_error(logger_debug, "El fresh start no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->punto_montaje == NULL || strlen(configuracion->punto_montaje) == 0) {
        log_error(logger_debug, "El punto de montaje no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->retardo_operacion == NULL || strlen(configuracion->retardo_operacion) == 0) {
        log_error(logger_debug, "El retardo de operacion no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->retardo_acceso_bloque == NULL || strlen(configuracion->retardo_acceso_bloque) == 0) {
        log_error(logger_debug, "El retardo de acceso a bloque no puede ser nulo o vacio");
        return false;
    }
    if (configuracion->log_level < LOG_LEVEL_TRACE || configuracion->log_level > LOG_LEVEL_ERROR) {
        log_error(logger_debug, "El nivel de logueo es invalido");
        return false;
    }
    return true;
}

t_log* crear_logger_debug() {
    return log_create("storage_debug.log", "storage", true, LOG_LEVEL_ERROR);
}
