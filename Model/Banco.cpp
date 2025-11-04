#include "Banco.h"
#include <iostream>
#include <stdexcept>
#include <cmath>       // Para std::abs
#include <algorithm>   // ¡HEADER CLAVE PARA LOS ALGORITMOS!
#include <functional>  // Para std::function (aunque lambda es más simple)

/**
 * @file Banco8.cpp
 * @brief IMPLEMENTACIÓN del Modelo Banco usando algoritmos STL.
 */

void Banco::agregarCuenta(std::string titular, double saldoInicial) {
    this->cuentas.emplace_back(proximoIdCuenta, titular, saldoInicial);
    proximoIdCuenta++;
}

void Banco::agregarTransaccion(Transaccion trans) {
    this->filaDeEspera.push(trans);
}

// --- MÉTODO ACTUALIZADO (Clase 22) ---
// Usa std::find_if para buscar un iterador a la cuenta.
std::vector<CuentaBancaria>::iterator Banco::buscarCuenta(int id) {
    // 1. Definimos la función lambda que sirve como predicado de búsqueda.
    // Captura 'id' por valor. Recibe una 'cuenta' y devuelve true si es la que buscamos.
    auto predicado_busqueda = [id](const CuentaBancaria& cuenta) {
        return cuenta.getId() == id;
    };

    // 2. Usamos el algoritmo std::find_if
    return std::find_if(cuentas.begin(), cuentas.end(), predicado_busqueda);
}

// --- NUEVO MÉTODO (Clase 22) ---
// Versión pública y constante de buscarCuenta, ideal para la Vista.
const CuentaBancaria* Banco::getCuentaPorId(int id) const {
    auto predicado_busqueda = [id](const CuentaBancaria& cuenta) {
        return cuenta.getId() == id;
    };
    
    // Usamos find_if en una versión const del vector.
    auto iterador = std::find_if(cuentas.cbegin(), cuentas.cend(), predicado_busqueda);

    if (iterador != cuentas.cend()) {
        return &(*iterador); // Devuelve un puntero constante al objeto encontrado
    }
    return nullptr; // No se encontró
}

std::vector<std::string> Banco::procesarFila() {
    std::vector<std::string> reporte;
    while (!filaDeEspera.empty()) {
        Transaccion trans = filaDeEspera.front();
        filaDeEspera.pop();

        // Usamos nuestro método interno que ahora usa find_if
        auto iteradorCuenta = buscarCuenta(trans.idCuenta);

        if (iteradorCuenta != cuentas.end()) {
            try {
                if (trans.monto > 0) {
                    iteradorCuenta->depositar(trans.monto);
                    reporte.push_back("EXITO: Deposito de $" + std::to_string(trans.monto) + " a cuenta " + std::to_string(trans.idCuenta));
                } else {
                    iteradorCuenta->retirar(std::abs(trans.monto));
                    reporte.push_back("EXITO: Retiro de $" + std::to_string(std::abs(trans.monto)) + " de cuenta " + std::to_string(trans.idCuenta));
                }
            } catch (const std::exception& e) {
                reporte.push_back("FALLO (Cuenta " + std::to_string(trans.idCuenta) + "): " + e.what());
            }
        } else {
            reporte.push_back("FALLO: Cuenta " + std::to_string(trans.idCuenta) + " no encontrada.");
        }
    }
    return reporte;
}

const std::vector<CuentaBancaria>& Banco::getCuentas() const {
    return this->cuentas;
}

// --- NUEVO MÉTODO (Clase 23) ---
// Usa std::sort para devolver una copia ordenada del vector.
std::vector<CuentaBancaria> Banco::getRankingDeCuentas() const {
    std::vector<CuentaBancaria> copiaCuentas = this->cuentas;

    // 1. Definimos la lambda de comparación.
    // Devuelve true si 'a' debe ir ANTES que 'b' (mayor saldo).
    auto lambda_comparacion = [](const CuentaBancaria& a, const CuentaBancaria& b) {
        return a.getSaldo() > b.getSaldo(); // Orden descendente
    };

    // 2. Usamos el algoritmo std::sort
    std::sort(copiaCuentas.begin(), copiaCuentas.end(), lambda_comparacion);

    return copiaCuentas;
}

// --- NUEVO MÉTODO (Clase 22) ---
// Usa std::for_each para modificar todos los elementos.
void Banco::aplicarInteresMensual(double tasa) {
    // 1. Definimos la lambda de acción.
    // Recibe 'cuenta' por REFERENCIA (&) para poder modificarla.
    auto lambda_aplicar_interes = [tasa](CuentaBancaria& cuenta) {
        if (cuenta.getSaldo() > 0) {
            double interes = cuenta.getSaldo() * tasa;
            try {
                cuenta.depositar(interes);
            } catch (...) { /* Ignorar errores en este caso */ }
        }
    };

    // 2. Usamos el algoritmo std::for_each
    std::for_each(cuentas.begin(), cuentas.end(), lambda_aplicar_interes);
}
