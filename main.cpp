#include "Sistema.h"

// ============================================================
// FUNÇÃO PRINCIPAL DO PROGRAMA
// ============================================================
int main() {
    Sistema sistema; // Os carrinhos são liberados pelo unique_ptr.
    sistema.executar();
    return 0;
}
