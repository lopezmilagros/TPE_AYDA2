#ifndef SERVICIOS_H_INCLUDED
#define SERVICIOS_H_INCLUDED

#include <iostream>
#include <fstream>
#include "Grafo.h"
#include "Rutas.h"
#include "Aeropuerto.h"
#include "Reservas.h"
#include <set>
#include <vector>


using namespace std;

void cargar_aeropuertos(string path, map<string, Aeropuerto> & mapa_aeropuertos, Grafo<Rutas> & Aeropuertos);
void cargar_aeropuertos_rutas(string path, Grafo<Rutas> & Aeropuertos, set <string> & set_aerolineas);
void cargar_rutas(string path,map <string, Aeropuerto>& mapa_aeropuertos, Grafo<Rutas> & Aeropuertos, multimap <string, Reservas> mapa_reservas, set <string> & set_aerolineas);
void cargar_reservas(string path, multimap <string, Reservas> & mapa_reservas);
void menu(Grafo<Rutas> Aeropuertos, map <string, Aeropuerto> mapa_aeropuertos, multimap <string, Reservas> mapa_reservas, set <string> set_aerolineas, bool & listado);
void listar_aeropuertos(map <string, Aeropuerto> mapa_aeropuertos, vector<string>& nombres_aero, bool & listado);
void listar_aerolineas(set<string> set_aerolineas);
void listar_reservas(multimap <string, Reservas> mapa_reservas);
void vuelos_directos(string origen, string destino, string aerolinea, Grafo<Rutas> Aeropuertos, map<string, Aeropuerto>  mapa_aeropuertos);
void obtener_vuelos_aerolinea(Grafo<Rutas> Aeropuertos,string origen,string destino,map<string, Aeropuerto> mapa_aeropuertos, set<string> set_aerolineas, vector<string> nombres_aero);
void DFS(Grafo<Rutas> Aeropuertos, string aero, int numero_origen, int numero_destino, bool visitado[], list<list<string>> & solucion, list<string> sol, double kilometros, vector<string> nombres_aero, list<double>& KM);
void Servicio3(Grafo <Rutas> Aeropuertos, string origen, map <string, Aeropuerto> mapa_aeropuertos, vector<string> nombres_aero);
void problema_viajante(Grafo <Rutas> Aeropuertos, int numero_origen, int aeropuerto_actual, list <int> solucion, int cantidad_aeropuertos, bool visitado[], double kilometros, double cota_mayor, double & comparacion, list<int> & sol_final);
bool hijo (int & nrohijo, list<Grafo<Rutas> :: Arco> & adyacentes, int & prox);
void calcular_sol (list<int> solucion, double kilometros, double & comparacion, list<int>  & sol_final);

#endif // SERVICIOS_H_INCLUDED
