#include "Rutas.h"

Rutas::Rutas()
{
    //ctor
}

Rutas::cargar_Rutas(double kilometros, string cabotaje, map<string, int> aerolinea_asientos)
{
    this->kilometros=kilometros;
    this->cabotaje=cabotaje;
    this->aerolinea_asientos= aerolinea_asientos;
}

double Rutas::devolver_kilometros() const
{
    return kilometros;
}

string Rutas::devolver_cabotaje() const
{
    return cabotaje;
}

map<string, int> Rutas::devolver_aerolinea() const
{
    return aerolinea_asientos;
}

Rutas::~Rutas()
{
    //dtor
}
