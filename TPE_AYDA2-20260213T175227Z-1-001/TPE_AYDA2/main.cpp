#include <iostream>
#include <fstream>
#include "Grafo.h"
#include "Rutas.h"
#include "Aeropuerto.h"
#include "Servicios.h"
#include "Reservas.h"

using namespace std;

int main()
{
    Grafo<Rutas> Aeropuertos;
    map <string, Aeropuerto> mapa_aeropuertos;
    multimap <string, Reservas> mapa_reservas;
    set <string> set_aerolineas;
    cargar_aeropuertos("datasets/AeropuertosS2.txt", mapa_aeropuertos, Aeropuertos);
    cargar_reservas("datasets/ReservasS2.txt", mapa_reservas);
    cargar_rutas("datasets/RutasS2.txt", mapa_aeropuertos, Aeropuertos, mapa_reservas, set_aerolineas);
    bool listado=false;
    menu(Aeropuertos, mapa_aeropuertos, mapa_reservas, set_aerolineas, listado);
    return 0;
}
void cargar_aeropuertos(string path, map <string, Aeropuerto> & mapa_aeropuertos, Grafo<Rutas> & Aeropuertos)
{
    ifstream origen(path.c_str());
    if (!origen.is_open())
        cout << "No se pudo abrir el archivo: " << path << endl;
    else {
        //cout << "AEROPUERTOS " << endl;
        //cout << "------------------------" << endl;
        Aeropuerto auxiliar;
        int numero_aeropuerto=0;
        while (!origen.eof()) {
            string linea;
            getline(origen,linea);
            size_t primera_pos = linea.find(',');
            string nombre_aeropuerto = linea.substr(0, primera_pos);
            size_t segunda_pos = linea.find(',', primera_pos + 1);
            string nombre_ciudad = linea.substr(primera_pos + 1, segunda_pos - primera_pos - 1);
            string pais = linea.substr(segunda_pos + 1);

            //cout <<numero_aeropuerto<<". "<<nombre_aeropuerto /<< " - " << nombre_ciudad << " - " << pais/ << endl;
            Aeropuerto auxiliar;
            auxiliar.cargar_Aeropuerto(numero_aeropuerto,nombre_aeropuerto, pais, nombre_ciudad);
            mapa_aeropuertos[nombre_aeropuerto]=auxiliar;
            Aeropuertos.agregar_vertice(numero_aeropuerto);
            numero_aeropuerto++;
        }
    }
}

void cargar_aerolineas_rutas(string & aerolineas, map<string, int>& aerolinea_asientos, set <string> & set_aerolineas)
{
    //Se elimina la llave inicial
    aerolineas = aerolineas.substr(1);
    size_t inicial = 0;
    size_t pos = 0;
    size_t pos_final = aerolineas.find('}');
    while ((pos != std::string::npos) && (pos + 1 < pos_final)) {
        pos = aerolineas.find(',', inicial);
        string dato_aerolinea = aerolineas.substr(inicial, pos - inicial);
        size_t pos_separador = dato_aerolinea.find('-');
        string aerolinea = dato_aerolinea.substr(0, pos_separador);
        string asientos_texto = dato_aerolinea.substr(pos_separador + 1);
        int asientos = atoi(asientos_texto.c_str());

        //cout <<endl<<endl<<"[ " << aerolinea << " - " << asientos << " ]" << endl;
        inicial = pos + 1;
        aerolinea_asientos[aerolinea]=asientos;
        set_aerolineas.insert(aerolinea);
    }
}


void cargar_rutas(string path, map<string, Aeropuerto> & mapa_aeropuertos, Grafo<Rutas> & Aeropuertos,multimap <string, Reservas> mapa_reservas, set <string> & set_aerolineas)
{
    ifstream origen(path.c_str());
    if (!origen.is_open())
        cout << "No se pudo abrir el archivo: " << path << endl;
    else {
        //cout << "RUTAS " << endl;
        //cout << "------------------------" << endl;
        Rutas rutas_aeropuertos;
        Aeropuerto origen2;
        Aeropuerto destino;
        std::pair<std::multimap<std::string, Reservas>::iterator, std::multimap<std::string, Reservas>::iterator> rango;
        multimap<string, Reservas>::iterator it;
        map<string, int> aerolinea_asientos;
        map<string, int> aerolinea_asientos_do;
        map<string, int>::iterator it2;
        int suma;
        string aux_aero;
        Reservas aux;
        while (!origen.eof()) {
            string linea;
            getline(origen,linea);
            size_t primera_pos = linea.find(',');
            string nombre_aeropuerto_origen = linea.substr(0, primera_pos);

            size_t segunda_pos = linea.find(',', primera_pos + 1);
            string nombre_aeropuerto_destino = linea.substr(primera_pos + 1, segunda_pos - primera_pos - 1);

            size_t tercera_pos = linea.find(',', segunda_pos + 1);
            string distancia_texto = linea.substr(segunda_pos + 1, tercera_pos - segunda_pos - 1);
            double distancia = atof(distancia_texto.c_str());

            size_t cuarta_pos = linea.find(',', tercera_pos + 1);
            string cabotaje_texto = linea.substr(tercera_pos + 1, cuarta_pos - tercera_pos - 1);

            string aerolineas = linea.substr(cuarta_pos + 1);

            //cout << nombre_aeropuerto_origen << " - " << nombre_aeropuerto_destino << " - " << distancia << " - "
              //  << cabotaje_texto << " - ";

            aerolinea_asientos.clear();
            cargar_aerolineas_rutas(aerolineas, aerolinea_asientos, set_aerolineas);
            aerolinea_asientos_do=aerolinea_asientos;

            for (it2= aerolinea_asientos.begin(); it2!= aerolinea_asientos.end(); it2++)
            {
                aux_aero= it2-> first;
                rango = mapa_reservas.equal_range(aux_aero);
                    for (it = rango.first; it != rango.second;)
                    {
                        aux = it-> second;
                        if ((aux.devolver_origen()==nombre_aeropuerto_origen) && (aux.devolver_destino()==nombre_aeropuerto_destino))
                        {
                            suma = aerolinea_asientos[aux_aero] - aux.devolver_reservados();
                            aerolinea_asientos[aux_aero] = suma;
                            it = mapa_reservas.erase(it); //si ya lo agrego no es necesario que este
                        }
                        else
                        {
                            it++;
                        }
                    }
            }
            rutas_aeropuertos.cargar_Rutas(distancia, cabotaje_texto, aerolinea_asientos);
            origen2 = mapa_aeropuertos.at(nombre_aeropuerto_origen);
            destino= mapa_aeropuertos.at(nombre_aeropuerto_destino);
            Aeropuertos.agregar_arco(origen2.devolver_numero(),destino.devolver_numero() , rutas_aeropuertos); //de origen a destino
            for (it2= aerolinea_asientos_do.begin(); it2!= aerolinea_asientos_do.end(); it2++)
            {
                aux_aero= it2-> first;
                rango = mapa_reservas.equal_range(aux_aero);
                    for (it = rango.first; it != rango.second;)
                    {
                        aux = it-> second;
                        if ((aux.devolver_origen()==nombre_aeropuerto_destino) && (aux.devolver_destino()==nombre_aeropuerto_origen))
                        {
                            suma = aerolinea_asientos_do[aux_aero] - aux.devolver_reservados();
                            aerolinea_asientos_do[aux_aero] = suma;
                            it = mapa_reservas.erase(it); //si ya lo agrego no es necesario que este
                        }
                        else
                        {
                            it++;
                        }
                    }
            }
            rutas_aeropuertos.cargar_Rutas(distancia, cabotaje_texto, aerolinea_asientos_do);
            Aeropuertos.agregar_arco(destino.devolver_numero(), origen2.devolver_numero(), rutas_aeropuertos); //de destino a origen
        }
    }
}


void cargar_reservas(string path, multimap <string, Reservas> & mapa_reservas)
{
    ifstream origen(path.c_str());
    if (!origen.is_open())
        cout << "No se pudo abrir el archivo: " << path << endl;
    else {
        //cout << "RESERVAS " << endl;
        //cout << "------------------------" << endl;
        while (!origen.eof()) {
            string linea;
            getline(origen,linea);
            size_t primera_pos = linea.find(',');
            string nombre_aeropuerto_origen = linea.substr(0, primera_pos);

            size_t segunda_pos = linea.find(',', primera_pos + 1);
            string nombre_aeropuerto_destino = linea.substr(primera_pos + 1, segunda_pos - primera_pos - 1);

            size_t tercera_pos = linea.find(',', segunda_pos + 1);
            string aerolinea = linea.substr(segunda_pos + 1, tercera_pos - segunda_pos - 1);

            string asientos_reservados_texto = linea.substr(tercera_pos + 1);
            int asientos_reservados = atoi(asientos_reservados_texto.c_str());

            //cout <<nombre_aeropuerto_origen << " - " << nombre_aeropuerto_destino << " - " << aerolinea
              //  << " - " << asientos_reservados << endl;

            Reservas auxiliar_reserva;
            auxiliar_reserva.agregar_reserva(nombre_aeropuerto_origen, nombre_aeropuerto_destino, asientos_reservados);
            mapa_reservas.insert(std::make_pair(aerolinea, auxiliar_reserva));

            //cout<<endl<< "cargar reservas  en aerolinea "<< aerolinea<<endl;
        }
    }
}
