#pragma once

#include "../Models/Grafo.h"
#include "../Models/TiposDiagnostico.h"

#include <vector>
#include <functional>

namespace MathOsSky
{
    // Analiza las conexiones necesarias para completar un ciclo hamiltoniano
    class DiagnosticoHamiltoniano
    {
    private:
        static std::vector<ConexionFaltante> findConexionesFaltantes(const Grafo& grafo, const std::vector<int>& ruta);  // Devuelve las conexiones faltantes de una ruta sin duplicados y con extremos normalizados

    public:
        // Devuelve el diagnostico hamiltoniano desde un origen fijo
        static ResultadoDiagnosticoHamiltoniano analyze(const Grafo& grafo, int origen, const std::function<void(std::size_t, std::size_t)>& progress = {});
    };
}
