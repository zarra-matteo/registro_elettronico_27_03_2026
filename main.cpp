#include <iostream>
#include <string>
#include <algorithm>
using namespace std;


void inseriscistudente(string classe[], int &nstudenti, float mate[], float info[], float ita[],float media[]);
float inseriscivoto(string materia);
float calcolamedia ( float mate[], float info[], float ita[],int i);
float mediaclasse(float media[],int nstudenti);
void cercastudente (string classe[],float media[],int nstudenti);
void controllosoglia(string studenti[], float media[], int nstudenti);
void migliorepermateria(string studenti[],float votimateria[],int nstudenti,string nomemateria);
void visualizzappello (string studenti[],float media[],int nstudenti);
int main() {

    float mate[30], info[30], ita[30], media[30];
    int nstudenti = 0;
    string studenti[30];
    int scelta;
    do {
        cout << "\n ------ CLASSEVIVA ------" << endl;
        cout << "1. Aggiungi studenti" << endl;
        cout << "2. Visualizza appello e medie" << endl;
        cout << "3. Cerca uno studente" << endl;
        cout << "4. Vedi i migliori per materia" << endl;
        cout << "5. Verifica soglia insufficienze" << endl;
        cout << "0. Esci" << endl;
        cout << "Inserisci un opzione: ";
        cin >> scelta;
        switch (scelta) {
            case 1:
                inseriscistudente(studenti, nstudenti, mate, info, ita, media);
                break;
            case 2:
                if (nstudenti >0)
                visualizzappello(studenti, media, nstudenti);
                else cout <<"il registro e' vuoto"<<endl;
                break;
            case 3:
                if (nstudenti >0)
                cercastudente(studenti, media, nstudenti);
                else cout <<"il registro e' vuoto"<<endl;
                break;
            case 4:
                if(nstudenti > 0) {
                    migliorepermateria(studenti, mate, nstudenti, "Matematica");
                    migliorepermateria(studenti, info, nstudenti, "Informatica");
                    migliorepermateria(studenti, ita, nstudenti, "Italiano");
                } else {
                    cout << "Nessun dato presente" << endl;
                }
                break;
            case 5: if (nstudenti > 0)
                controllosoglia(studenti, media, nstudenti);
            else cout << "Il registro e' vuoto" << endl;
                break;

            case 0:
                cout << "arrivederci, grazie per aver usato il programma!" << endl;
                break;
            default:
                cout << "Opzione errata!" << endl;
        }
    } while (scelta != 0);
    return 0;
}


void inseriscistudente(string classe[], int &nstudenti, float mate[], float info[], float ita[], float media[]) {
    int quanti;
    cout << "Buongiorno prof, quanti studenti vuoi aggiungere? " << endl;
    cin >> quanti;
    int pospartenza = nstudenti;
    int totaleaggiunta = nstudenti + quanti;

    if (totaleaggiunta > 30) {
        cout << "Limite raggiunto, riprova" << endl;
        return;
    }
    for (int i = pospartenza; i < totaleaggiunta; i++) {
        cin.ignore(1000, '\n');
        cout << "Inserisci il nome dello studente " << i + 1 << ": ";
        getline(cin, classe[i]);
        mate[i] = inseriscivoto("matematica");
        info[i] = inseriscivoto("info");
        ita[i] = inseriscivoto("ita");
        media[i] = calcolamedia(mate, info, ita, i);

        cout << "Media di " << classe[i] << ": " << media[i] << endl;
    }

    nstudenti = totaleaggiunta;

    for (int i = 0; i < nstudenti - 1; i++) {
        for (int j = 0; j < nstudenti - i - 1; j++) {
            if (classe[j] > classe[j + 1]) {
                swap(classe[j], classe[j + 1]);
                swap(mate[j], mate[j + 1]);
                swap(info[j], info[j + 1]);
                swap(ita[j], ita[j + 1]);
                swap(media[j], media[j + 1]);
            }
        }
    }

}
float inseriscivoto(string materia) {
    float voto;
    do {
        cout <<"inserisci il voto di: "<<materia<<endl;
        cin >> voto;
        if (voto < 0 || voto > 10) {
            cout <<"il voto non e' stato memorizzato, riprova"<<endl;
        }
    }while (voto <0 || voto > 10);
    return voto;
}
float calcolamedia ( float mate[], float info[], float ita[],int i){
    float media = (mate[i]+info[i]+ita[i])/3.0;
return media;
}
float mediaclasse(float media[],int nstudenti) {
    float somma = 0;
    for (int i = 0; i < nstudenti; i++) {
        somma += media[i];
    }
    return somma/nstudenti;
}

void cercastudente(string classe[], float media[], int nstudenti) {
    string nomecercato;
    cin.ignore(1000, '\n');
    cout << "Inserisci il cognome e nome dello studente da cercare: " << endl;
    getline(cin, nomecercato);
    bool trovato = false;
    for (int i = 0; i < nstudenti; i++) {
        if (classe[i] == nomecercato) {
            cout << "Lo studente: " << classe[i] << " ha la media di: " << media[i] << endl;
            trovato = true;
        }
    }

    if (!trovato) {
        cout << "Lo studente non appartiene alla classe" << endl;
    }
}
void controllosoglia(string studenti[], float media[], int nstudenti) {
    float soglia;
    cout << "Inserisci la soglia: ";
    cin >> soglia;
    cout << "Studenti con la media sotto la soglia " << soglia << ":" << endl;
    for (int i = 0; i < nstudenti; i++) {
        if (media[i] < soglia) {
            cout << "- " << studenti[i] << " Media: " << media[i] << endl;
        }
    }
}
void migliorepermateria(string studenti[],float votimateria[],int nstudenti,string nomemateria) {
    float maxvoto = -1;
    int pos = 0;
    for (int i = 0; i < nstudenti; i++) {
        if (votimateria[i]>maxvoto) {
            maxvoto = votimateria[i];
            pos = i;
        }
    }
    cout <<"lo studente: "<<studenti[pos]<<" ha il voto piu' alto in: "<<nomemateria<<" con il voto: "<<maxvoto<<endl;
}
void visualizzappello (string studenti[],float media[],int nstudenti) {
    cout <<"\n --- CLASSEVIVA ---"<<endl;
    for (int i = 0; i < nstudenti; i++) {
        cout <<i+1<<": "<<studenti[i]<<" | media: "<<media[i]<<endl;

    }
}