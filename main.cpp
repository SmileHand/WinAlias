#include<string>
#include<iostream>
#include<fstream>

bool modoDebug = true;

void uso(){
  std::cout << "para usar alias ingrese alias nombre_de_alias=\"comando\""<<std::endl;
}

void armarAlias(std::string alias, std::string comando){
  std::ofstream batComando(alias+".bat");
  
  if (batComando.is_open()){
    batComando <<"@echo off \n";
    batComando << comando;
    batComando.close();
    std::cout << "alias "<<alias<<" exitosamente creado";

  }else {
    std::cout << "el alias "<<alias<<" no se pudo crear, contacte a SmileHand para mas informacion"<<std::endl;
  }
}
void debug(std::string mensaje,bool debugMode = modoDebug){
  if(debugMode)std::cout << "[Debug] "<<mensaje<<std::endl;
}

int main (int argc, char *argv[]) {
  debug("Prueva del debug");

  if (!argv[1]||argv[1]=="help"){
    debug ("y esto?");
    uso();
    return 0;
  }
  debug(argv[0]);
  debug("que sucede aqui");

  int letras = 0;
  while (argv[1][letras]){
    letras++;
  }

  bool ponerNombre=false;
  bool inicioCadena=false;
  bool finalCadena=false;
  std::string alias = "";
  std::string comando = "";
  for (int i=0; i<letras;i++){
    debug(alias);
    debug(comando);
    if (finalCadena) armarAlias(alias,comando);
    if(argv[1][0]=='='){
      uso();
      return 0;
    }
    if(!ponerNombre)alias += argv[1][i];
    if (argv[1][i]=='='&&i!=0) ponerNombre = true;
    if (inicioCadena&&argv[1][i]=='"') finalCadena = true;
    if (ponerNombre&&argv[1][i]=='"') inicioCadena = true;
    if (inicioCadena)comando += argv[1][i];
  }

  return 0;
}
