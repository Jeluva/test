#include <headers/main.h>

int main(int argc, char* argv[]) {
    inicializar_master(argc, argv);

    crear_servidor_para_queryControl();
    return 0;
}


