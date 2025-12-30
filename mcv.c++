#include<iostream>
using namespace std;

int main(){
    int filas,cols;

    cout<<"Ingrese el numero de Ofertas (max "<<100<<"): ";
    cin>>filas;
    cout<<"Ingrese el numero de Demandas (max "<<100<<"): ";
    cin>>cols;

    if(filas<0||columnas<0){
        cout<<"Error: Digite valores positivos para las ofertas y las demandas"<<endl;
        return 1;
    }
    if(filas>100||cols>100){
        cout<<"Error: El tamano excede el limite maximo permitido."<<endl;
        return 1;
    }

    int oferta[100];
    int demanda[100];
    double costos[100][100];
    int asignacion[100][100];
    int totalO=0, totalD=0;

    for(int i=0; i<filas; i++){
        for(int j=0; j<cols; j++){
            asignacion[i][j]=0;
        }
    }

    cout<<"\nIngrese la Oferta por Origen:\n";
    for(int i=0; i<filas; i++){
        cout<< "Origen "<<i+1<<": ";
        cin>>oferta[i];
        if(oferta[i]<0){
            cout<<"Error: Digite valores positivos"<<endl;
            return 1;
        }
        totalO+=oferta[i];
    }
    cout<<"\nOferta total: "<<totalO<<endl;

    cout<<"\nIngrese la Demanda por Destino:\n";
    for(int j=0; j<cols; j++){
        cout<<"Destino "<<j+1<<": ";
        cin>>demanda[j];
        if(demanda[j]<0){
            cout<<"Error: Digite valores positivos"<<endl;
            return 1;
        }
        totalD+=demanda[j];
    }
    cout<<"\nDemanda total: "<<totalD<<endl;

    if(totalO!=totalD){
        cout<<"\nError: La oferta total y demanda total deben de ser iguales."<<endl;
        return 1;
    }

    cout<<"\nIngrese la Matriz de Costos:\n";
    for(int i=0; i<filas; i++){
        for(int j=0; j<cols; j++){
            cout<<"Costo O"<<i+1<<" -> D"<<j+1<<": ";
            cin>>costos[i][j];
        }
    }

    int iteracion=1;
    while(true){
        bool hayOferta=false;
        bool hayDemanda=false;

        for(int i=0; i<filas; i++) if(oferta[i]>0) hayOferta=true;
        for(int j=0; j<cols; j++) if(demanda[j]>0) hayDemanda=true;

        if(!hayOferta||!hayDemanda) break;

        cout<<"\n========================================\n";
        cout<<"ITERACION "<<iteracion<<"\n";
        cout<<"========================================\n";

        cout<<"Estado actual de la tabla:\n\t";
        for(int j=0; j<cols; j++) cout<<"D"<<j+1<<"\t";
        cout<<"Oferta\n";

        for(int i=0; i<filas; i++){
            cout<<"O"<<i+1<<"\t";
            for(int j=0; j<cols; j++){
                if(oferta[i]>0 && demanda[j]>0)
                    cout<<costos[i][j]<<"\t";
                else
                    cout<<"X\t";
            }
            cout<<oferta[i]<<"\n";
        }
        cout<<"Dem.\t";
        for(int j=0; j<cols; j++) cout<<demanda[j]<<"\t";

        cout<<"\n\nAnalisis de formula N=Cij/min(Oi, Dj):\n";
        double minN=999999999.0;
        int selI=-1;
        int selJ=-1;
        int selVol=0;

        for(int i=0; i<filas; i++){
            if(oferta[i]==0)continue;
            for(int j=0; j<cols; j++){
                if(demanda[j]==0)continue;

                int volumenPosible=(oferta[i]<demanda[j])?oferta[i]:demanda[j];
                double N=costos[i][j]/volumenPosible;

                cout<<"  Celda ["<<i+1<<","<<j+1<< "]: "
                     <<costos[i][j]<<" / "
                     <<volumenPosible<<" = "<<N<<"\n";

                if(N<minN){
                    minN=N;
                    selI=i;
                    selJ=j;
                    selVol=volumenPosible;
                }
            }
        }

        if(selI==-1) break;

        cout<<"\nSeleccion: Ruta O"<<selI+1<<"-D"<<selJ+1
            <<" con N minimo "<<minN<<"\n";
        cout<<"Accion: Asignar "<<selVol<<" unidades.\n";

        asignacion[selI][selJ]+=selVol;
        oferta[selI]-=selVol;
        demanda[selJ]-=selVol;
        iteracion++;
    }

    cout<<"\n****************************************\n";
    cout<<"           RESULTADO FINAL              \n";
    cout<<"****************************************\n";
    cout<<"\nMatriz de Asignaciones:\n\t";
    for(int j=0; j<cols; j++) cout<<"D"<<j+1<<"\t";
    cout<<"\n";

    double costoTotal=0;
    for(int i=0; i<filas; i++){
        cout<<"O"<<i+1<<"\t";
        for(int j=0; j<cols; j++){
            cout<<asignacion[i][j]<<"\t";
            costoTotal+=asignacion[i][j]*costos[i][j];
        }
        cout<<"\n";
    }
    cout<<"\nCosto Total (Z) = "<<costoTotal<<"\n";

    return 0;
}
