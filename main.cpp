#include "Sistema.h"

int main() {
    Sistema sistema; // Os carrinhos são liberados pelo unique_ptr.
    sistema.executar();
    return 0;
}
