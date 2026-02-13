#include "Reservas.h"

Reservas::Reservas()
{
    //ctor
}

Reservas:: agregar_reserva(string origen, string destino, int reservados)
{
    this->origen = origen;
    this-> destino = destino;
    this-> reservados = reservados;
}
string Reservas::devolver_origen() const
{
    return(this->origen);
}
string Reservas::devolver_destino() const
{
    return(this->destino);
}
int Reservas::devolver_reservados() const
{
    return(this->reservados);
}

Reservas::~Reservas()
{
    //dtor
}
