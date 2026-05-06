#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;


struct comprador {
    int idUsuario;
    string nombre, correo, clave, direccion, pago;
};

struct producto {
    int idProducto;
    string nombre, descripcion;
    double precio;
    int stock;
};

struct comentarios {
    int idComentario;
    string producto; 
    string usuario;
    string texto;
    string fecha;
};

struct carritocompras {
    int idCarrito;
    int idUsuarioDuenio;
    string nombreProducto;
    double precioProducto;
};


vector<comprador> listaUsuarios;
vector<producto> listaProductos;
vector<comentarios> listaComentarios; 
vector<carritocompras> listaCarrito;


void cargarUsuarios() {
    ifstream archivo("Usuarios.txt");
    string linea, basura;
    getline(archivo, basura);
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string sId, nom, corr, cla, dir, pag;
        getline(ss, sId, ','); getline(ss, nom, ','); getline(ss, corr, ',');
        getline(ss, cla, ','); getline(ss, dir, ','); getline(ss, pag, ',');
        comprador temp;
        temp.idUsuario = atoi(sId.c_str());
        temp.nombre = nom; temp.correo = corr; temp.clave = cla;
        temp.direccion = dir; temp.pago = pag;
        listaUsuarios.push_back(temp);
    }
    archivo.close();
}

void cargarProductos() {
    ifstream archivo("Productos.txt");
    string linea, basura;
    getline(archivo, basura);
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string sId, nom, des, sPre, sSto;
        getline(ss, sId, ','); getline(ss, nom, ','); getline(ss, des, ',');
        getline(ss, sPre, ','); getline(ss, sSto, ',');
        producto temp;
        temp.idProducto = atoi(sId.c_str());
        temp.nombre = nom; temp.descripcion = des;
        temp.precio = atof(sPre.c_str());
        temp.stock = atoi(sSto.c_str());
        listaProductos.push_back(temp);
    }
    archivo.close();
}

void cargarComentarios() {
    ifstream archivo("Comentarios.txt");
    string linea, basura;
    getline(archivo, basura);
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string sId, prod, usu, txt, fec;
        getline(ss, sId, ','); getline(ss, prod, ','); getline(ss, usu, ',');
        getline(ss, txt, ','); getline(ss, fec, ',');
        comentarios temp;
        temp.idComentario = atoi(sId.c_str());
        temp.producto = prod; 
        temp.usuario = usu; 
        temp.texto = txt;
        temp.fecha = fec;
        listaComentarios.push_back(temp);
    }
    archivo.close();
}


int login() {
    string c, p;
    cout << "\n--- LOGIN ---" << endl;
    cout << "Correo: "; cin >> c;
    cout << "Clave: "; cin >> p;
    for (int i = 0; i < listaUsuarios.size(); i++) {
        if (listaUsuarios[i].correo == c && listaUsuarios[i].clave == p) return i;
    }
    return -1;
}

void mostrarUsuarios() {
    cout << "\n--- LISTA DE USUARIOS ---" << endl;
    for (int i = 0; i < listaUsuarios.size(); i++) {
        string nomM = listaUsuarios[i].nombre;
        for (int j = 0; j < nomM.length(); j++) nomM[j] = toupper(nomM[j]);
        cout << "Nombre: " << nomM << " | Correo: " << listaUsuarios[i].correo << endl;
    }
}

void mostrarStockBajo() {
    cout << "\n--- STOCK BAJO (<15) ---" << endl;
    for (int i = 0; i < listaProductos.size(); i++) {
        if (listaProductos[i].stock < 15)
            cout << "- " << listaProductos[i].nombre << " (Stock: " << listaProductos[i].stock << ")" << endl;
    }
}

void buscarComentariosPorFecha() {
    string fechaB;
    cout << "\nFecha limite (AAAA-MM-DD): "; cin >> fechaB;
    bool encontro = false;
    for (int i = 0; i < listaComentarios.size(); i++) {
        if (listaComentarios[i].fecha >= fechaB) {
            cout << "[" << listaComentarios[i].fecha << "] " << listaComentarios[i].usuario 
                 << " dijo: " << listaComentarios[i].texto << endl;
            encontro = true;
        }
    }
    if (!encontro) cout << "No hay comentarios." << endl;
}

void comprar(int pos) {
    int idB;
    cout << "\nID del producto: "; cin >> idB;
    for (int i = 0; i < listaProductos.size(); i++) {
        if (listaProductos[i].idProducto == idB && listaProductos[i].stock > 0) {
            listaProductos[i].stock--;
            carritocompras item;
            item.idCarrito = listaCarrito.size() + 1;
            item.idUsuarioDuenio = listaUsuarios[pos].idUsuario;
            item.nombreProducto = listaProductos[i].nombre;
            item.precioProducto = listaProductos[i].precio;
            listaCarrito.push_back(item);
            cout << "¡Agregado!" << endl;
            return;
        }
    }
    cout << "No disponible." << endl;
}

void verMiCarrito(int idU) {
    cout << "\n--- MI CARRITO ---" << endl;
    double total = 0;
    for (int i = 0; i < listaCarrito.size(); i++) {
        if (listaCarrito[i].idUsuarioDuenio == idU) {
            cout << "- " << listaCarrito[i].nombreProducto << " ($" << listaCarrito[i].precioProducto << ")" << endl;
            total += listaCarrito[i].precioProducto;
        }
    }
    cout << "Total: $" << total << endl;
}

int main() {
    cargarUsuarios();
    cargarProductos();
    cargarComentarios();

    int pos = login();
    if (pos != -1) {
        int op = -1;
        while (op != 0) {
            cout << "\n1.Stock Bajo\n2.Comentarios\n3.Usuarios\n4.Comprar\n5.Carrito\n0.Salir\nOpc: ";
            cin >> op;
            if (op == 1) mostrarStockBajo();
            if (op == 2) buscarComentariosPorFecha();
            if (op == 3) mostrarUsuarios();
            if (op == 4) comprar(pos);
            if (op == 5) verMiCarrito(listaUsuarios[pos].idUsuario);
        }
    } else {
        cout << "Error de login." << endl;
    }
    return 0;
}
