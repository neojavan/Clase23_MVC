#ifndef CONSOLA_H
#define CONSOLA_H

#include <string>
#include <vector>
#include "../Model/CuentaBancaria.h"
#include "../Model/Transaccion.h"

/**
 * @class VistaConsola (Vista)
 * @brief Responsable de toda la interacción (cout/cin) con el usuario.
 */
class VistaConsola {
public:
    static int mostrarMenu();
    static CuentaBancaria pedirDatosNuevaCuenta(); // Simulación
    static Transaccion pedirDatosTransaccion();
    static int pedirIdCuenta(); // Nuevo
    static double pedirTasaInteres(); // Nuevo

    static void mostrarReporte(const std::string& titulo, const std::vector<std::string>& reporte);
    static void mostrarCuentas(const std::vector<CuentaBancaria>& cuentas);
    static void mostrarMensaje(const std::string& mensaje);
    static void mostrarDetalleCuenta(const CuentaBancaria* cuenta); // Nuevo
    static void esperarEnter();
    static void limpiarBufferEntrada();
};

#endif //CONSOLA_H
