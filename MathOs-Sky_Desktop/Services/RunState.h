#pragma once
#include "../Algorithms/SolucionadorTSP.h"
#include "../Algorithms/DiagnosticoHamiltoniano.h"
#include <atomic>
#include <algorithm>
#include <utility>
#include <stdexcept>
namespace MathOsSky {
struct CancelledRun {};
// Worker-owned result; UI reads only after completion. Progress is atomic.
struct RunState {
    Grafo graph;
    int origin;
    Metrica metric;
    unsigned revision;
    std::atomic<bool> cancelled{false};
    std::atomic<int> percent{0};
    std::atomic<int> phase{0};
    ResultadoTSP result;
    ResultadoDiagnosticoHamiltoniano diagnosis;
    explicit RunState(const Grafo& g,int o,Metrica m,unsigned r):graph(g),origin(o),metric(m),revision(r){}
    void execute() {
        auto report=[this](std::size_t done,std::size_t total){if(cancelled.load())throw CancelledRun{};percent.store(total?static_cast<int>(100*done/total):0);};
        report(0,1); result=SolucionadorTSP::solve(graph,origin,metric,report);
        if(result.cantidadCiclosValidos==0){phase.store(1);percent.store(0);diagnosis=DiagnosticoHamiltoniano::analyze(graph,origin,report);}
        report(1,1);
    }
};
inline std::pair<std::size_t,std::size_t> pageBounds(std::size_t count,std::size_t page,std::size_t size=100) {
    if(!size||size>100||page>(count? (count-1)/size:0)) throw std::out_of_range("Page");
    auto start=page*size;return {start,std::min(count,start+size)};
}
}
