#include <iostream>
#include <string>
#include <vector> 

using namespace std;

struct Producto {
    string nombre;
    int codigo;
    int cantidad;
    double precio;
};

int buscarProducto(Producto inventario[], int n, int codBusqueda) {
    for (int i = 0; i < n; i++) {
        if (inventario[i].codigo == codBusqueda) {
            return i;
        }
    }
    return -1;
}

void mostrarMenu() {
    cout << "\n--- GESTION DE INVENTARIO ---" << endl;
    cout << "1. Agregar nuevo producto" << endl;
    cout << "2. Listar todos los productos" << endl;
    cout << "3. Actualizar cantidad" << endl;
    cout << "4. Reporte de bajo inventario" << endl;
    cout << "5. Salir" << endl;
    cout << "Seleccione una opcion: ";
}

void agregarProducto(Producto inventario[], int &n) {
    if (n >= 100) {
        cout << "Error: Inventario lleno." << endl;
        return;
    }

    int nuevoCod;
    cout << "\nIngrese el codigo del nuevo producto: ";
    cin >> nuevoCod;

    
    if (buscarProducto(inventario, n, nuevoCod) != -1) {
        cout << "Error: Ya existe un producto con ese codigo." << endl;
        return;
    }

    inventario[n].codigo = nuevoCod;
    cout << "Nombre: ";
    cin >> inventario[n].nombre;
    cout << "Cantidad: ";
    cin >> inventario[n].cantidad;
    cout << "Precio: ";
    cin >> inventario[n].precio;
    
    n++;
    cout << "Producto agregado con exito." << endl;
}

void listarProductos(Producto inventario[], int n) {
    if (n == 0) {
        cout << "\nEl inventario esta vacio." << endl;
        return;
    }
    cout << "\n--- LISTA TOTAL DE PRODUCTOS ---" << endl;
    for (int i = 0; i < n; i++) {
        cout << "ID: " << inventario[i].codigo << " | " << inventario[i].nombre 
             << " | Stock: " << inventario[i].cantidad << " | Precio: $" << inventario[i].precio << endl;
    }
}

void actualizarCantidad(Producto inventario[], int n) {
    int codBusqueda, nuevaCantidad;
    cout << "\nActualizar cantidad" << endl;
    cout << "Ingrese el codigo del producto: ";
    cin >> codBusqueda;

    int indice = buscarProducto(inventario, n, codBusqueda); 

    if (indice != -1) {
        cout << "Producto encontrado: " << inventario[indice].nombre << endl;
        cout << "Ingrese la nueva cantidad: ";
        cin >> nuevaCantidad;
        inventario[indice].cantidad = nuevaCantidad;
        cout << "Cantidad actualizada correctamente." << endl;
    } else {
        cout << "Error: El producto no existe." << endl;
    }
}

void generarReporteBajoInventario(Producto inventario[], int n) {
    cout << "\nReporte de productos con cantidades menores a 5 unidades" << endl;
    bool hayBajo = false;
    for (int i = 0; i < n; i++) {
        if (inventario[i].cantidad < 5) {
            cout << "Nombre: " << inventario[i].nombre << " | Codigo: " << inventario[i].codigo
                 << " | Cantidad: " << inventario[i].cantidad << endl;
            hayBajo = true;
        }
    }
    if (!hayBajo) {
        cout << "No hay productos en estado critico." << endl;
    }
}

int main() {
    Producto inventario[100];
    int totalProductos = 0;
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;

        switch (opcion) {
            case 1: agregarProducto(inventario, totalProductos); break;
            case 2: listarProductos(inventario, totalProductos); break;
            case 3: actualizarCantidad(inventario, totalProductos); break;
            case 4: generarReporteBajoInventario(inventario, totalProductos); break;
            case 5: cout << "Saliendo del sistema ..." << endl; break;
            default: cout << "Opcion no valida." << endl;
        }
    } while (opcion != 5);

    return 0;
}
