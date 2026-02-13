#ifndef RUTAS_H
#define RUTAS_H
#include "string"
#include <map>
using namespace std;

class Rutas
{
    public:
        Rutas();
        cargar_Rutas(double kilometros, string cabotaje, map<string, int> aerolinea_asientos);
        double devolver_kilometros() const;
        string devolver_cabotaje() const;
        map<string, int> devolver_aerolinea() const;
        virtual ~Rutas();

    private:
        double kilometros;
        string cabotaje;
        map <string, int> aerolinea_asientos;

};

#endif // RUTAS_H
