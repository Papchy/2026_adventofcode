#include "utils.hh"

/*
DAY 4:
Each line of text in the list represents a single barcode. Barcodes consist of an ordered list of any of six colors: red (r), orange (o), yellow (y), green (g), blue (b), and violet (v).
Each instruction consists of a single color, and once you push "print", it will repeat that list of instructions until it has produced a barcode of the desired length.
If you provide the printer with merely rgb, then it will repeat that sequence until the correct length is reached, producing exactly the desired output of rgbrgbrgbr (the final gb or any future rgbs are cut off automatically). So, the fewest instructions you could give the barcode printer to produce rgbrgbrgbr is 3.
question 1:
Figure out the fewest number of instructions required to reprint each barcode in the list. What is the total number of required instructions?
question 2:
Start by removing all of the newlines in your document; this will leave you with the actual, very long barcode that needs reprinting.
What is the fewest number of instructions required to reprint the single giant barcode?
*/

constexpr size_t nb_couleurs = 7;
char couleurs[nb_couleurs] = {'r','o','y','g','b','v'};

using ligne = string;

using vector_ligne = vector<ligne>;

void lire_data(string filename, vector_ligne& data){
    ifstream fichier(filename, ios::in);{  // on ouvre en lecture
 
        if(fichier)
        {
            ligne l;
            while(getline(fichier, l))  // tant que l'on peut mettre la ligne dans "contenu"
            {
                data.push_back(l);
            }
            fichier.close();
        }
        else cerr << "Impossible d'ouvrir le fichier !" << endl;
    }
}

void lire_data_string(string filename, ligne& data){
    data = "";
    ifstream fichier(filename, ios::in);{  // on ouvre en lecture
 
        if(fichier)
        {
            ligne l;
            while(getline(fichier, l))  // tant que l'on peut mettre la ligne dans "contenu"
            {
                data+=l;
            }
            fichier.close();
        }
        else cerr << "Impossible d'ouvrir le fichier !" << endl;
    }
}

bool instruction_egal_ligne(ligne l, ligne instruction){
    for(int i=0; i<l.length();++i){
        if(l[i]=='?') continue;
        if (l[i]!=instruction[i]) return false;
    }
    return true;
}

char test_interro(ligne l, int taille_instruction, int i){
    int t = i + taille_instruction;
    char couleur_t = couleurs[0];
    char couleur_T = couleurs[0];
    bool premiere_couleur = false;
    while(t<l.length()){
        couleur_t = l[t];
        t+=taille_instruction;
        if (couleur_t == '?') continue;
        if (!premiere_couleur) {
            couleur_T = couleur_t;  
            premiere_couleur = true;
        }
        if (couleur_t != couleur_T) return '0';
    }
    return couleur_T;

}

int compter_instruction(ligne l,int taille_instruction){
    if(taille_instruction>l.length()) return -1;
    ligne instruction;
    for(int i =0;i<taille_instruction;++i){
        if(l[i] == '?') {
            vector<int> resultats;
            char test = test_interro(l,taille_instruction,i);
            if (test == '0') return compter_instruction(l,taille_instruction+1);
            instruction.push_back(test);
            continue;
        }
        instruction.push_back(l[i]);
    }
    while(instruction.length()<l.length()){
        instruction+=instruction;
    }
    instruction.resize(l.length());
    if(instruction_egal_ligne(l,instruction)) return taille_instruction;
    else return compter_instruction(l,taille_instruction+1);
}

int total(vector_ligne data){
    int t = compter_instruction(data[0],1);
    for (int i = 1; i<data.size(); ++i){
        t+=compter_instruction(data[i],1);
    }
    return t;
}

int main(int argc, char* argv[]) {
    std::string filename = argv[1];
    int question = stoi(argv[2]);

    if (question == 1) {
        vector_ligne v_l;
    
        lire_data(filename,v_l);

        cout << total(v_l) << endl;
    }
    if (question == 2) {
        ligne l;
        lire_data_string(filename,l);
        cout << compter_instruction(l,1) << endl;;
    }
}