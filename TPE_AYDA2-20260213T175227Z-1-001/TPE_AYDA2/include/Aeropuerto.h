#ifndef AEROPUERTO_H
#define AEROPUERTO_H
#include "string"

using namespace std;

class Aeropuerto
{
    public:
        Aeropuerto();
        cargar_Aeropuerto(int numero, string nombre, string pais, string ciudad);
        int devolver_numero() const;
        string devolver_nombre() const;
        string devolver_pais() const;
        string devolver_ciudad() const;
        bool operator < (const Aeropuerto & otroAeropuerto) const;
        virtual ~Aeropuerto();

    private:
        int numero;
        string nombre;
        string pais;
        string ciudad;
};

#endif // AEROPUERTO_H
