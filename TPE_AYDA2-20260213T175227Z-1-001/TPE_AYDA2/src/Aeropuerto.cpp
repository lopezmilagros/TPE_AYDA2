#include "Aeropuerto.h"

Aeropuerto::Aeropuerto()
{
    //ctor
}

Aeropuerto::cargar_Aeropuerto(int numero, string nombre, string pais, string ciudad)
{
    this->numero=numero;
    this->nombre=nombre;
    this->pais=pais;
    this->ciudad=ciudad;
}

int Aeropuerto:: devolver_numero() const
{
    return numero;
}

string Aeropuerto::devolver_nombre() const
{
    return nombre;
}

string Aeropuerto::devolver_pais() const
{
    return pais;
}

string Aeropuerto:: devolver_ciudad() const
{
    return ciudad;
}

Aeropuerto::~Aeropuerto()
{
    //dtor
}
