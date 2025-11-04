#ifndef BANCO_H
#define BANCO_H

#include <vector>
#include <queue>
#include <string>
#include "CuentaBancaria.h"
#include "Transaccion.h"

/**
 * @class Banco (Modelo)
 * @brief Clase principal del modelo. Gestiona las cuentas y transacciones.
 * AHORA usa algoritmos de la STL para operaciones complejas.
 */
class Banco {
private:
    std::vector<CuentaBancaria> cuentas;
    std::queue<Transaccion> filaDeEspera;
    int proximoIdCuenta = 1;

    // Método de utilidad (ahora usará std::find_if)
    std::vector<CuentaBancaria>::iterator buscarCuenta(int id);

public:
    void agregarCuenta(std::string titular, double saldoInicial);
    void agregarTransaccion(Transaccion trans);
    std::vector<std::string> procesarFila();
    const std::vector<CuentaBancaria>& getCuentas() const;

    // --- NUEVOS MÉTODOS (Clase 22) ---

    // Método que usa std::find_if para devolver un puntero constante.
    const CuentaBancaria* getCuentaPorId(int id) const;

    // Método que usa std::sort para devolver un vector ordenado.
    std::vector<CuentaBancaria> getRankingDeCuentas() const;

    // Método que usa std::for_each para modificar las cuentas.
    void aplicarInteresMensual(double tasa);
};

#endif //BANCO_H
