#include <iostream>
#include <string>
#include <iomanip> // Para tabular bonito con setw()

using namespace std;

struct Equipo {
    string nombre;
    int partidosJugados;
    int partidosGanados;
    int partidosEmpatados;
    int partidosPerdidos;
    int puntos;
};

// --- PROTOTIPOS DE FUNCIONES ---
void reconstruirDatos(Equipo equipos[], int total);
void mostrarTabla(Equipo equipos[], int total, bool ascendente);
void equipoMasEmpatado(Equipo equipos[], int total);
void buscarEquipo(Equipo equipos[], int total);
bool esConsistente(Equipo e);
void agregarEquipo(Equipo equipos[], int &total, int limite);

int main() {
    int totalEquipos = 16;
    const int MAX_EQUIPOS = 20; // 16 iniciales + 4 permitidos
    
    Equipo equipos[MAX_EQUIPOS] = {
        {"Andrómeda FC",12,4,0,0,13}, {"Vulcano Academia",11,2,0,0,10},
        {"Orión Confederación",11,4,0,0,14}, {"Sirio Estrellas",10,6,0,0,20},
        {"Caronte Titanes",11,1,0,0,6}, {"Quíron Cometas",10,5,0,0,17},
        {"Pegaso Púlsares",11,7,0,0,24}, {"Osos Cósmicos",11,5,0,0,18},
        {"Vía Láctea Nómadas",11,6,0,0,20}, {"Leónidas FC",11,5,0,0,16},
        {"Cangrejo Fortaleza",11,4,0,0,16}, {"Cefeo Cúmulo",11,3,0,0,14},
        {"Atlético Interestelar",11,4,0,0,16}, {"Deportivo Galáctico",11,2,0,0,8},
        {"Estrella Estelar",11,5,0,0,17}, {"Inter Galaxia",10,2,0,0,10}
    };

    // Paso inicial: Arreglar los ceros de los datos entregados
    reconstruirDatos(equipos, totalEquipos);

    int opcion;
    do {
        cout << "\n--- MENU TORNEO INTERGALACTICO ---" << endl;
        cout << "1. Tabla de posiciones (Mayor a menor puntos)" << endl;
        cout << "2. Tabla de posiciones (Menor a mayor puntos)" << endl;
        cout << "3. Equipo con mas empates" << endl;
        cout << "4. Buscar informacion de un equipo" << endl;
        cout << "5. Agregar nuevo equipo" << endl;
        cout << "6. Salir" << endl;
        cout << "Seleccione: ";
        cin >> opcion;
        cin.ignore(); // Limpiar el buffer para leer nombres con espacios

        switch(opcion) {
            case 1: mostrarTabla(equipos, totalEquipos, false); break;
            case 2: mostrarTabla(equipos, totalEquipos, true); break;
            case 3: equipoMasEmpatado(equipos, totalEquipos); break;
            case 4: buscarEquipo(equipos, totalEquipos); break;
            case 5: agregarEquipo(equipos, totalEquipos, MAX_EQUIPOS); break;
        }
    } while (opcion != 6);

    return 0;
}

// LÓGICA DE RECONSTRUCCIÓN: 
// Puntos = (3*G) + (1*E) -> E = Puntos - (3*G)
// Jugados = G + E + P -> P = Jugados - G - E
void reconstruirDatos(Equipo equipos[], int total) {
    for (int i = 0; i < total; i++) {
        equipos[i].partidosEmpatados = equipos[i].puntos - (3 * equipos[i].partidosGanados);
        equipos[i].partidosPerdidos = equipos[i].partidosJugados - equipos[i].partidosGanados - equipos[i].partidosEmpatados;
    }
}

void mostrarTabla(Equipo equipos[], int total, bool ascendente) {
    // Ordenamiento burbuja
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            bool condicion = ascendente ? (equipos[j].puntos > equipos[j+1].puntos) : (equipos[j].puntos < equipos[j+1].puntos);
            if (condicion) {
                Equipo temp = equipos[j];
                equipos[j] = equipos[j+1];
                equipos[j+1] = temp;
            }
        }
    }

    cout << "\n" << left << setw(25) << "Nombre" << "PJ  PG  PE  PP  PTS" << endl;
    for (int i = 0; i < total; i++) {
        cout << left << setw(25) << equipos[i].nombre 
             << equipos[i].partidosJugados << "   " << equipos[i].partidosGanados << "   " 
             << equipos[i].partidosEmpatados << "   " << equipos[i].partidosPerdidos << "   " 
             << equipos[i].puntos << endl;
    }
}

void equipoMasEmpatado(Equipo equipos[], int total) {
    int maxEmpates = -1, indice = 0;
    for (int i = 0; i < total; i++) {
        if (equipos[i].partidosEmpatados > maxEmpates) {
            maxEmpates = equipos[i].partidosEmpatados;
            indice = i;
        }
    }
    cout << "\nEl equipo con mas empates es: " << equipos[indice].nombre << " con " << maxEmpates << " partidos." << endl;
}

void buscarEquipo(Equipo equipos[], int total) {
    string nombreBusqueda;
    cout << "Nombre del equipo a buscar: ";
    getline(cin, nombreBusqueda);
    for (int i = 0; i < total; i++) {
        if (equipos[i].nombre == nombreBusqueda) {
            cout << "\nInformacion de " << equipos[i].nombre << ":" << endl;
            cout << "- Jugados: " << equipos[i].partidosJugados << "\n- Ganados: " << equipos[i].partidosGanados 
                 << "\n- Empatados: " << equipos[i].partidosEmpatados << "\n- Perdidos: " << equipos[i].partidosPerdidos 
                 << "\n- Puntos: " << equipos[i].puntos << endl;
            return;
        }
    }
    cout << "Equipo no encontrado." << endl;
}

bool esConsistente(Equipo e) {
    bool ptsOk = (e.puntos == (3 * e.partidosGanados + e.partidosEmpatados));
    bool jugOk = (e.partidosJugados == (e.partidosGanados + e.partidosEmpatados + e.partidosPerdidos));
    return (ptsOk && jugOk);
}

void agregarEquipo(Equipo equipos[], int &total, int limite) {
    if (total >= limite) {
        cout << "Error: No se pueden agregar mas de 4 equipos nuevos." << endl;
        return;
    }
    Equipo nuevo;
    cout << "Nombre: "; getline(cin, nuevo.nombre);
    cout << "PJ: "; cin >> nuevo.partidosJugados;
    cout << "PG: "; cin >> nuevo.partidosGanados;
    cout << "PE: "; cin >> nuevo.partidosEmpatados;
    cout << "PP: "; cin >> nuevo.partidosPerdidos;
    cout << "PTS: "; cin >> nuevo.puntos;

    if (esConsistente(nuevo)) {
        equipos[total] = nuevo;
        total++;
        cout << "Equipo agregado exitosamente." << endl;
    } else {
        cout << "\nADVERTENCIA: Los datos no son consistentes matematicamente. No se guardo el equipo." << endl;
    }
}