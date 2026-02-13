#ifndef RESERVAS_H
#define RESERVAS_H
#include "string"

using namespace std;

class Reservas
{
    public:
        Reservas();
        agregar_reserva(string origen, string destino, int reservados);
        string devolver_origen() const;
        string devolver_destino() const;
        int devolver_reservados() const;
        virtual ~Reservas();
    private:
        string origen;
        string destino;
        int reservados;
};

#endif // RESERVAS_H
