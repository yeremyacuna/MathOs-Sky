#pragma once
#include "../Models/Grafo.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numeric>
#include <set>
#include <stdexcept>
#include <vector>

namespace MathOsSky {
struct Department { const wchar_t* name; const wchar_t* capital; double lat, lon; };
inline double dms(int d,int m,int s) { return -(d+m/60.0+s/3600.0); }
inline const Department& department(int id) {
    // Exact DMS catalog from the approved web; INEI 2019.
    static const Department data[] = {
        {L"Amazonas", L"Chachapoyas", dms(6,13,46), dms(77,52,22)},
        {L"Áncash", L"Huaraz", dms(9,31,47), dms(77,31,45)},
        {L"Apurímac", L"Abancay", dms(13,37,44), dms(72,53,10)},
        {L"Arequipa", L"Arequipa", dms(16,23,36), dms(71,31,44)},
        {L"Ayacucho", L"Ayacucho", dms(13,9,37), dms(74,13,31)},
        {L"Cajamarca", L"Cajamarca", dms(7,9,17), dms(78,30,39)},
        {L"Cusco", L"Cusco", dms(13,31,9), dms(71,58,36)},
        {L"Huancavelica", L"Huancavelica", dms(12,47,13), dms(74,58,17)},
        {L"Huánuco", L"Huánuco", dms(9,55,48), dms(76,14,23)},
        {L"Ica", L"Ica", dms(14,3,49), dms(75,43,45)},
        {L"Junín", L"Huancayo", dms(12,4,15), dms(75,12,32)},
        {L"La Libertad", L"Trujillo", dms(8,6,0), dms(79,1,50)},
        {L"Lambayeque", L"Chiclayo", dms(6,46,1), dms(79,51,2)},
        {L"Lima", L"Lima", dms(12,2,43), dms(77,1,51)},
        {L"Loreto", L"Iquitos", dms(3,44,53), dms(73,14,39)},
        {L"Madre de Dios", L"Puerto Maldonado", dms(12,35,37), dms(69,10,36)},
        {L"Moquegua", L"Moquegua", dms(17,11,39), dms(70,56,0)},
        {L"Pasco", L"Cerro de Pasco", dms(10,40,57), dms(76,15,25)},
        {L"Piura", L"Piura", dms(5,9,9), dms(80,39,28)},
        {L"Puno", L"Puno", dms(15,50,25), dms(70,1,41)},
        {L"San Martín", L"Moyobamba", dms(6,2,5), dms(76,58,27)},
        {L"Tacna", L"Tacna", dms(18,0,7), dms(70,15,7)},
        {L"Tumbes", L"Tumbes", dms(3,34,16), dms(80,27,33)},
        {L"Ucayali", L"Pucallpa", dms(8,22,5), dms(74,32,36)},
    };
    if(id<0 || id>=24) throw std::out_of_range("Department ID");
    return data[id];
}
inline Conexion estimate(int a,int b) {
    const auto& x=department(a); const auto& y=department(b);
    const double rad=3.14159265358979323846/180;
    const double s=std::sin((y.lat-x.lat)*rad/2), t=std::sin((y.lon-x.lon)*rad/2);
    const double h=std::max(0.0,std::min(1.0,s*s+std::cos(x.lat*rad)*std::cos(y.lat*rad)*t*t));
    const double d=6371*2*std::atan2(std::sqrt(h),std::sqrt(1-h));
    if(!(d>0)) throw std::invalid_argument("Distinct destinations required");
    const double movement=60*(std::min(d,200.0)/300+std::max(0.0,d-200)/650);
    return {true,d,30+movement,20+.15*d+.30*movement};
}
class Random32 {
    uint32_t state;
public:
    explicit Random32(uint32_t seed):state(seed) {}
    double next() { uint32_t t=(state+=0x6D2B79F5u); t=(t^(t>>15))*(t|1u); t^=t+(t^(t>>7))*(t|61u); return (t^(t>>14))/4294967296.0; }
    void shuffle(std::vector<int>& a) { for(int i=static_cast<int>(a.size())-1;i>0;--i) std::swap(a[i],a[static_cast<int>(next()*(i+1))]); }
};
inline void validateIds(const std::vector<int>& ids) {
    if(ids.size()<5||ids.size()>10||std::set<int>(ids.begin(),ids.end()).size()!=ids.size()) throw std::invalid_argument("Select 5 to 10 distinct departments");
    for(int id:ids) department(id);
}
inline std::vector<int> selectDepartments(int n,uint32_t seed) {
    if(n<5||n>10) throw std::invalid_argument("Destination count");
    std::vector<int> ids(24); std::iota(ids.begin(),ids.end(),0); Random32 rng(seed); rng.shuffle(ids); ids.resize(n); std::sort(ids.begin(),ids.end()); return ids;
}
inline Grafo generateScenario(const std::vector<int>& ids,uint32_t seed,bool guarantee,double probability) {
    validateIds(ids); if(!std::isfinite(probability)||probability<0||probability>1) throw std::invalid_argument("Probability");
    int n=static_cast<int>(ids.size()); Grafo graph(n); Random32 rng(seed);
    auto add=[&](int a,int b){auto p=estimate(ids[a],ids[b]);graph.addConexion(a,b,p.distancia,p.tiempo,p.costo);};
    if(guarantee){std::vector<int> order(n);std::iota(order.begin(),order.end(),0);rng.shuffle(order);for(int i=0;i<n;++i)add(order[i],order[(i+1)%n]);}
    for(int a=0;a<n;++a)for(int b=a+1;b<n;++b)if(!graph.hasConexion(a,b)&&rng.next()<probability)add(a,b);
    return graph;
}
enum class WeightLevel { Normal, Unusual, Invalid };
struct WeightRule { double usualMin,usualMax,allowedMin,allowedMax,absoluteMin,absoluteMax; };
inline WeightRule weightRule(int field) {
    static const WeightRule rules[]={{.75,2.5,.4,4,.01,10000},{.7,3,.3,6,.1,14400},{.6,3,.2,6,.01,100000}};
    if(field<0||field>2) throw std::out_of_range("Weight field");
    return rules[field];
}
inline WeightLevel assessWeight(int field,double value,double reference) {
    auto r=weightRule(field);
    if(!std::isfinite(value)||!std::isfinite(reference)||reference<=0||value<=0||value<std::max(r.absoluteMin,reference*r.allowedMin)||value>std::min(r.absoluteMax,reference*r.allowedMax))return WeightLevel::Invalid;
    return value<reference*r.usualMin||value>reference*r.usualMax?WeightLevel::Unusual:WeightLevel::Normal;
}
}
