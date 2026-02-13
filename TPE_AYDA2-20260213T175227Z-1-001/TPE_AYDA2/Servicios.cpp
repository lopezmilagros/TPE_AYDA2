#include "Servicios.h"
#include <iostream>
#include <fstream>
#include <cfloat>
#include <iomanip>


void menu(Grafo<Rutas> Aeropuertos, map <string, Aeropuerto> mapa_aeropuertos, multimap <string, Reservas> mapa_reservas, set <string> set_aerolineas, bool & listado)
{
    cout<<setw(50) << "MENU" <<endl;
    cout<<setw(70)<<"Ingrese el numero del servicio deseado"<<endl;
    cout<<setw(53)<< "1. Listar aeropuertos"<< endl <<setw(50)<< "2. Listar reservas"<<endl;
    cout<<setw(58)<<"3. Verificar vuelo directo"<<endl<<setw(71)<<"4. Obtener vuelos de la misma aerolinea"<<endl<<setw(58)<<"5. Circuito de aeropuertos"<<endl<<setw(40)<<"6. Salir"<<endl<<endl;
    cout <<setw(50)<< "Opcion: ";
    int opcion;
    cin>>opcion;

    //system("CLS");
    string aux;
    while (opcion != 6)
    {
        if (opcion == 1)
        {
            vector<string> nombres_aero(mapa_aeropuertos.size());
            listar_aeropuertos(mapa_aeropuertos, nombres_aero, listado);
            cout<< endl<<"Presione cualquier letra para volver al menu ";
            cin >> aux;
            system("CLS");
        }
        if (opcion == 2)
        {
            listar_reservas(mapa_reservas);
        }
        if (opcion == 3)
        {
            vector<string> nombres_aero(mapa_aeropuertos.size());
            listar_aeropuertos(mapa_aeropuertos, nombres_aero, listado);
            listar_aerolineas(set_aerolineas);
            std::string origen, destino, aerolinea;
            cout<<endl<<"Ingrese el nombre del aeropuerto de origen"<<endl;
            std::cin >> std::ws;
            std::getline(std::cin, origen);
            cout<<endl<<"Ingrese el nombre del aeropuerto de destino"<<endl;
            std::cin >> std::ws;
            std::getline(std::cin, destino);
            std::cout<<endl<<"Ingrese la aerolinea que desee"<<endl;
            std::cin >> std::ws;
            std::getline(std::cin, aerolinea);
            cout<<endl;
            vuelos_directos(origen, destino, aerolinea, Aeropuertos, mapa_aeropuertos);
        }
        if (opcion == 4)
        {
            vector<string> nombres_aero(mapa_aeropuertos.size());
            listar_aeropuertos(mapa_aeropuertos, nombres_aero, listado);
            std::string origen, destino, aerolinea;
            cout<<endl<<"Ingrese el nombre del aeropuerto de origen"<<endl;
            std::cin >> std::ws;
            std::getline(std::cin, origen);
            cout<<endl<<"Ingrese el nombre del aeropuerto de destino"<<endl;
            std::cin >> std::ws;
            std::getline(std::cin, destino);
            cout<<endl;
            obtener_vuelos_aerolinea(Aeropuertos, origen, destino, mapa_aeropuertos, set_aerolineas, nombres_aero);

            cout<< endl<<"Presione cualquier letra para volver al menu ";
            cin >> aux;
            system("CLS");
        }
        if (opcion == 5)
        {
            vector<string> nombres_aero(mapa_aeropuertos.size());
            listar_aeropuertos(mapa_aeropuertos, nombres_aero, listado);
            std::string origen;
            cout<<endl<<"Ingrese el nombre del aeropuerto de origen"<<endl;
            std::cin >> std::ws;
            std::getline(std::cin, origen);
            cout<<endl;
            Servicio3(Aeropuertos, origen, mapa_aeropuertos, nombres_aero);

            cout<< endl<<"Presione cualquier letra para volver al menu ";
            cin >> aux;
            system("CLS");
        }
        if (opcion > 6)
        {
            cout<<"Numero invalido"<<endl;
        }
        if (opcion != 6)
        {
            cout<<setw(50) << "MENU" <<endl;
            cout<<setw(70)<<"Ingrese el numero del servicio deseado"<<endl;
            cout<<setw(53)<< "1. Listar aeropuertos"<< endl <<setw(50)<< "2. Listar reservas"<<endl;
            cout<<setw(58)<<"3. Verificar vuelo directo"<<endl<<setw(71)<<"4. Obtener vuelos de la misma aerolinea"<<endl<<setw(58)<<"5. Circuito de aeropuertos"<<endl<<setw(40)<<"6. Salir"<<endl<<endl;
            cout <<setw(50)<< "Opcion: ";
            cin>>opcion;
            system("CLS");
        }
    }
}

void listar_aeropuertos(map <string, Aeropuerto> mapa_aeropuertos, vector<string> & nombres_aero, bool & listado)
{
    system("CLS");
    cout << "Aeropuertos:" << endl;
    map <string, Aeropuerto>::iterator it = mapa_aeropuertos.begin();
    if (!listado) //si ya lo liste no vuelvo a hacer el archivo ni modificar el vector
    {
        listado=true;
        ofstream arch;
        arch.open("Listado_Aeropuertos.txt");
        for (it; it != mapa_aeropuertos.end(); it++)
        {
            cout<<" "<<it-> first <<endl;
            arch << it->first << "\n";
            nombres_aero[it->second.devolver_numero()]= it->first;
        }
        arch.close();
    }
    else
    {
        for (it; it != mapa_aeropuertos.end(); it++)
            cout<<" "<<it-> first <<endl;
    }

}

void listar_aerolineas(set<string> set_aerolineas)
{
    cout<< endl<<"Aerolineas:"<<endl;
    set<string>::iterator it= set_aerolineas.begin();
    for (it; it!=set_aerolineas.end(); it++)
        cout<<" " <<*it <<endl;
}

void listar_reservas(multimap <string, Reservas> mapa_reservas)
{
    system("CLS");
    cout<<"Reservas:"<<endl;
    ofstream arch;
    arch.open("Listado_Reservas.txt");
    Reservas aux_reservas;
    multimap <string, Reservas>:: iterator it = mapa_reservas.begin();
    for (it; it!= mapa_reservas.end(); it++)
    {
        aux_reservas= it->second;
        cout << aux_reservas.devolver_origen() << " - " << aux_reservas.devolver_destino() << ", " << it->first << ": " << aux_reservas.devolver_reservados() << " asientos reservados" << endl;
        arch << aux_reservas.devolver_origen() << " - " << aux_reservas.devolver_destino() << ", " << it->first << ": " << aux_reservas.devolver_reservados() << " asientos reservados" << endl;
    }
    arch.close();

    string aux;
    cout<<endl<< "Presione cualquier letra para volver al menu "<<endl;
    cin >> aux;
    system("CLS");

}

void vuelos_directos(string origen, string destino, string aerolinea, Grafo<Rutas> Aeropuertos, map<string, Aeropuerto>  mapa_aeropuertos)
{
    if ((mapa_aeropuertos.count(origen)) && (mapa_aeropuertos.count(destino)))
    {
        Aeropuerto aux_origen = mapa_aeropuertos[origen];
        int numero_origen = aux_origen.devolver_numero();
        Aeropuerto aux_destino = mapa_aeropuertos[destino];
        int numero_destino = aux_destino.devolver_numero();

        if (Aeropuertos.existe_arco(numero_origen, numero_destino))
        {
            Rutas aux_rutas;
            aux_rutas = Aeropuertos.costo_arco(numero_origen, numero_destino);
            map<string, int> existe_aerolinea;
            existe_aerolinea = aux_rutas.devolver_aerolinea();

            if (existe_aerolinea.count(aerolinea))
            {
                if (existe_aerolinea[aerolinea]!=0)
                {
                    cout<<"Los kilometros que requiere el viaje son: "<<aux_rutas.devolver_kilometros()<<endl;
                    cout<<"Quedan "<<existe_aerolinea[aerolinea]<<" asientos disponibles"<<endl;

                    //generar archivo
                    string nombre= "Servicio_1_" + origen + "_" + destino + "_" + aerolinea + ".txt";
                    ofstream arch;
                    arch.open(nombre);
                    arch<<"Los kilometros que requiere el viaje son: "<<aux_rutas.devolver_kilometros()<<endl;
                    arch<<"Quedan "<<existe_aerolinea[aerolinea]<<" asientos disponibles"<<endl;
                    arch.close();
                }
                else
                    cout<<"La aerolinea no posee asientos disponibles para el viaje"<<endl;
            }
            else
                cout<<"La aerolinea "<<aerolinea<<" no realiza viajes desde "<<origen<<" a "<<destino<<endl;
        }
        else
            cout<<"No existe viaje desde "<<origen<<" a "<<destino<<endl;
    }
    else
        cout<<"Los datos ingresados son incorrectos"<<endl;

    string aux;
    cout<<endl<<endl<< "Presione cualquier letra para volver al menu ";
    cin >> aux;
    system("CLS");
}

void obtener_vuelos_aerolinea(Grafo<Rutas> Aeropuertos, string origen, string destino,map<string,  Aeropuerto> mapa_aeropuertos, set <string> set_aerolineas, vector<string> nombres_aero)
{
    if ((mapa_aeropuertos.count(origen)) && mapa_aeropuertos.count(destino))
        if (origen != destino)
        {
            int tamano = Aeropuertos.devolver_longitud();
            bool visitado[tamano];
            for (int i = 0; i < tamano; i++)
                visitado[i] = false;

            Aeropuerto aux_origen = mapa_aeropuertos[origen];
            int numero_origen = aux_origen.devolver_numero();
            Aeropuerto aux_destino = mapa_aeropuertos[destino];
            int numero_destino = aux_destino.devolver_numero();

            set< string> :: iterator it = set_aerolineas.begin();
            list<string> sol;
            list<list<string>> solucion;
            double kilometros = 0;
            list<double> KM;
            map<string, pair<list<list<string>>, list<double>>> sol_final;

            for (it; it != set_aerolineas.end(); it++)
            {
                solucion.clear();
                KM.clear();
                DFS(Aeropuertos, *it, numero_origen, numero_destino, visitado, solucion, sol, kilometros, nombres_aero, KM);
                if (!solucion.empty())
                {
                    sol_final[*it]= make_pair(solucion, KM);
                }
            }



            string nombre= "Servicio_2_" + origen + "_" + destino + ".txt";
            ofstream arch;
            arch.open(nombre);
            if (!sol_final.empty())
            {
                map<string, pair<list<list<string>>, list<double>>> :: iterator it_mapa;
                list<list<string>> :: iterator i;
                list<double> :: iterator it_km;
                list<string> :: iterator j;
                for (it_mapa=sol_final.begin(); it_mapa!=sol_final.end(); it_mapa++)
                {
                    cout<< it_mapa->first << endl;
                    arch<< it_mapa->first << endl;
                    solucion= it_mapa->second.first;
                    KM= it_mapa->second.second;
                    it_km= KM.begin();
                    for (i= solucion.begin(); i!= solucion.end(); i++)
                    {
                        for (j=i->begin(); j!=i->end(); j++)
                        {
                            cout<< " -> "<< *j ;
                            arch<< " -> "<< *j ;
                        }
                        cout<<endl<< "Kilometros: " << *it_km;
                        arch<<endl<< "Kilometros: " << *it_km;
                        if (i->size()==2)
                        {
                            cout<< endl<<"Es un vuelo directo"<<endl<<endl;
                            arch<< endl<<"Es un vuelo directo"<<endl<<endl;
                        }
                        else
                        {
                            cout<< endl<<"Escalas: "<< i->size()-2<<endl<<endl;
                            arch<< endl<<"Escalas: "<< i->size()-2<<endl<<endl;
                        }
                        it_km++;
                    }
                }
            }
            else
            {
                cout<< endl<<"No hay viajes con la misma aerolinea de "<< origen<< " a " << destino<<endl;
                arch<< "No hay viajes con la misma aerolinea de "<< origen<< " a " << destino<<endl;
            }
            arch.close();
        }
        else
            cout<< "El origen y el destino ingresados son iguales"<<endl;
    else
        cout<<"Los datos ingresados son incorrectos"<<endl;
}

void DFS(Grafo<Rutas> Aeropuertos, string aero, int numero_origen, int numero_destino, bool visitado[], list<list<string>> & solucion, list<string> sol, double kilometros, vector<string> nombres_aero, list<double> & KM)
{
    visitado[numero_origen] = true;
    sol.push_back(nombres_aero.at(numero_origen));
    if (numero_origen == numero_destino)
    {
        solucion.push_back(sol);
        KM.push_back(kilometros);
    }
    else
    {
        list <Grafo<Rutas>::Arco> adyacentes;
        list <Grafo<Rutas>::Arco> :: iterator it;
        Aeropuertos.devolver_adyacentes(numero_origen, adyacentes);
        Rutas aux_ruta;

        for (it = adyacentes.begin(); it != adyacentes.end(); it++)
        {
            aux_ruta = it->devolver_costo();
            int aux = it->devolver_adyacente();
            if ((visitado[aux] == false) && (aux_ruta.devolver_aerolinea().count(aero)))
                if (aux_ruta.devolver_aerolinea().at(aero) != 0)
                {
                    kilometros = kilometros + aux_ruta.devolver_kilometros();
                    DFS(Aeropuertos, aero, aux, numero_destino, visitado, solucion, sol, kilometros, nombres_aero, KM);
                    kilometros = kilometros - aux_ruta.devolver_kilometros();
                }
        }
    }
    sol.pop_back();
    visitado[numero_origen] = false;
}

void Servicio3(Grafo <Rutas> Aeropuertos, string origen, map <string, Aeropuerto> mapa_aeropuertos, vector<string> nombres_aero)
{
    if (mapa_aeropuertos.count(origen))
    {
        int i = Aeropuertos.devolver_longitud();
        bool visitado[i];

        for (int j = 0; j<i; j++)
            visitado[j] = false;
        int cantidad_aeropuertos = 1;
        list<int> solucion;
        list<int> sol_final;

        int numero_origen = mapa_aeropuertos.at(origen).devolver_numero();
        int aeropuerto_actual = numero_origen;
        double cota_mayor = DBL_MAX;
        double kilometros = 0;
        problema_viajante(Aeropuertos, numero_origen, aeropuerto_actual, solucion, cantidad_aeropuertos, visitado, kilometros,cota_mayor, cota_mayor, sol_final);


        if (!sol_final.empty())
        {
            cout<<"Recorrido:"<<endl;
            string nombre= "Servicio_3_" + origen + ".txt";
            ofstream arch;
            arch.open(nombre);
            list<int> ::iterator it_sol = sol_final.begin();
            for (it_sol; it_sol != sol_final.end(); it_sol++)
            {
                cout<<nombres_aero.at(*it_sol)<<endl;
                arch<<nombres_aero.at(*it_sol)<<endl;
            }
            cout<< "La cantidad de kilometros del recorrido es " << cota_mayor << " y debe visitar " << Aeropuertos.devolver_longitud() << " aeropuertos" <<endl;
            arch<< "La cantidad de kilometros del recorrido es " << cota_mayor << " y debe visitar " << Aeropuertos.devolver_longitud() << " aeropuertos" <<endl;
            arch.close();
        }
        else
            cout << "No hay manera de recorrer el circuito" <<endl;
    }
    else
        cout<< "El aeropuerto ingresado es invalido"<<endl;
}

void problema_viajante(Grafo <Rutas> Aeropuertos, int numero_origen, int aeropuerto_actual, list <int> solucion, int  cantidad_aeropuertos, bool visitado[], double kilometros,double cota_mayor, double & comparacion, list<int> & sol_final)
{
    if ((aeropuerto_actual == numero_origen) && (cantidad_aeropuertos > 1))
        calcular_sol(solucion, kilometros, comparacion, sol_final);

    else
    {
        if (aeropuerto_actual != numero_origen)
            visitado[aeropuerto_actual] = true;

        list<Grafo<Rutas> :: Arco> adyacentes;
        Aeropuertos.devolver_adyacentes(aeropuerto_actual, adyacentes);
        list<Grafo<Rutas> :: Arco> :: iterator it = adyacentes.begin();


        int nrohijo = adyacentes.size();
        int prox;

        while (hijo(nrohijo, adyacentes, prox))
        {
            if (prox!=numero_origen)
            {
                if (!visitado[prox] == true) //poda
                {
                    kilometros = kilometros + Aeropuertos.costo_arco(aeropuerto_actual, prox).devolver_kilometros();
                    solucion.push_back(aeropuerto_actual);
                    cantidad_aeropuertos++;
                    problema_viajante(Aeropuertos, numero_origen, prox, solucion, cantidad_aeropuertos, visitado, kilometros, cota_mayor, comparacion, sol_final);
                    cantidad_aeropuertos--;
                    kilometros = kilometros - Aeropuertos.costo_arco(aeropuerto_actual, prox).devolver_kilometros();
                    solucion.pop_back();
                }
            }

            else
            {
                if (cantidad_aeropuertos == Aeropuertos.devolver_longitud())
                {
                    kilometros = kilometros + Aeropuertos.costo_arco(aeropuerto_actual, prox).devolver_kilometros();
                    solucion.push_back(aeropuerto_actual);
                    problema_viajante(Aeropuertos, numero_origen, prox, solucion, cantidad_aeropuertos, visitado, kilometros, cota_mayor, comparacion, sol_final);
                    solucion.pop_back();
                }
            }

            nrohijo = nrohijo-1;
            if ((kilometros < cota_mayor) && cantidad_aeropuertos == (Aeropuertos.devolver_longitud()))
                cota_mayor = kilometros;
        }
    }
    visitado[aeropuerto_actual] = false;
}

bool hijo (int & nrohijo, list<Grafo<Rutas> :: Arco> & adyacentes, int & prox)
{
    if ((nrohijo > 0) && (!adyacentes.empty()))
    {
        std::list<Grafo<Rutas>::Arco>::const_iterator it = adyacentes.begin();
        prox = it->devolver_adyacente();
        adyacentes.pop_front();
        return true;
    }
    else return false;
}

void calcular_sol (list<int> solucion, double kilometros, double & comparacion, list<int>  & sol_final)
{
    if (kilometros < comparacion)
    {
        sol_final = solucion;
        comparacion = kilometros;
    }
}
