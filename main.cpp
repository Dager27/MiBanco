#include <iostream>
using namespace std;

struct Cliente {
    string nom;
    int saldo;
};

typedef struct Cliente Cliente;

void menu() {
    cout << "MENU MI BANCO" << endl;
    cout << "1. Agregar cliente" << endl;
    cout << "2. Listar clientes" << endl;
    cout << "3. Consignar" << endl;
    cout << "4. Retirar" << endl;
    cout << "5. Transferir" << endl;
    cout << "6. Totales" << endl;
    cout << "0. Salir" << endl;
}

int main() {
    int opc, n = 0, suma;
    Cliente banco[100];

    do {
        string nom, origen, destino;
        int monto;
        menu();
        cout << "Opcion: "; cin >> opc;

        switch (opc) {
            case 1: // Agregar cliente
                if (n < 100) {
                    cout << "Nombre= ";
                    cin >> banco[n].nom;
                    banco[n].saldo = 0;
                    n++;
                } else {
                    cout << "No se pueden agregar mas clientes." << endl;
                }
                break;

            case 2: // Listar clientes
                for (int i = 0; i < n; i++) {
                    cout << banco[i].nom << " " << banco[i].saldo << endl;
                }
                break;

            case 3: // Consignar
                cout << "Nombre= "; cin >> nom;
                for (int i = 0; i < n; i++) {
                    if (banco[i].nom == nom) {
                        cout << "Monto a consignar= "; cin >> monto;
                        banco[i].saldo += monto;
                        cout << "Consignacion exitosa." << endl;
                    }
                }
                break;

            case 4: // Retirar
                cout << "Nombre= "; cin >> nom;
                for (int i = 0; i < n; i++) {
                    if (banco[i].nom == nom) {
                        cout << "Monto a retirar= "; cin >> monto;
                        if (monto <= banco[i].saldo) {
                            banco[i].saldo -= monto;
                            cout << "Retiro exitoso." << endl;
                        } else {
                            cout << "Fondos insuficientes." << endl;
                        }
                    }
                }
                break;

            case 5: // Transferir
                cout << "Nombre del cliente origen= "; cin >> origen;
                cout << "Nombre del cliente destino= "; cin >> destino;
                cout << "Monto a transferir= "; cin >> monto;

                {
                    int idxOrigen = -1, idxDestino = -1;
                    for (int i = 0; i < n; i++) {
                        if (banco[i].nom == origen) idxOrigen = i;
                        if (banco[i].nom == destino) idxDestino = i;
                    }
                    if (idxOrigen == -1 || idxDestino == -1) {
                        cout << "Uno de los clientes no existe." << endl;
                    } else if (banco[idxOrigen].saldo < monto) {
                        cout << "Fondos insuficientes en el cliente origen." << endl;
                    } else {
                        banco[idxOrigen].saldo -= monto;
                        banco[idxDestino].saldo += monto;
                        cout << "Transferencia exitosa." << endl;
                    }
                }
                break;

            case 6: // Totales
                suma = 0;
                for (int i = 0; i < n; i++) {
                    suma += banco[i].saldo;
                }
                cout << "El total de los saldos es: " << suma << endl;
                break;
        }
    } while (opc != 0);

    return 0;
}
