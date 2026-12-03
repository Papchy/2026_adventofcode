#include "utils.hh"

/*
DAY 3
The map is a grid where each position either contains a tree (#) or just ground (.). Your job is to count the number of times that four trees occur exactly at the four corners of a grid-aligned square.

Analyze your map of all the trees in the area. How many squares does the map contain?


question 2:
Your job is once again to count squares, but now, you'll need to include squares at any rotation
Analyze your map again. Allowing for rotated squares, how many squares does the map contain?
*/

using coo = pair<int,int>;

using matrice = vector<pair<coo,bool>>;

using matrice_carre = vector<bool>;

using matrice_carre_coo = vector<coo>;

//on return la taille d'une ligne et la taille d'une colonne
pair<int,int> lire_data(string filename, matrice& data, matrice_carre& data_only_carre, matrice_carre_coo& data_only_carre_coo){

    int compteurX = 0;
    int compteurY = 0;

    coo t(compteurX,compteurY);

    coo t_c(compteurX, compteurY);

    ifstream fichier(filename, ios::in);{  // on ouvre en lecture
 
        if(fichier)
        {
            string ligne;
            while(getline(fichier, ligne))
            {
                //cout << "la ligne : " << ligne << endl;  // on l'affiche
                string ligne_n =ligne;
                compteurX = 0;

                for (char c : ligne_n){

                    t.first = compteurX;
                    t.second = compteurY;

                    t_c.first = compteurX;
                    t_c.second = compteurY;

                    bool carre = (c == '#');

                    pair<coo,bool> t_pair(t,carre);

                    data.push_back(t_pair);

                    data_only_carre.push_back(carre);

                    if (carre) data_only_carre_coo.push_back(t_c);

                    ++compteurX;
                }

                ++compteurY;

            }
            fichier.close();
        }
        else cerr << "Impossible d'ouvrir le fichier !" << endl;
    }

    pair<int,int> t_T((data[data.size()-1].first.first) + 1, compteurY);
    return t_T;
}

void affichage_matrice(const matrice& data){
    int size_m = data.size();
    for (int i =0;i<size_m;++i) {
        cout << data[i].first.first << "/" << data[i].first.second << " : " << data[i].second<< endl;
    }
}

void affichage_matrice_carre(const matrice_carre& data, int taille_ligne){
    int size_m = data.size();
    int c = 0;
    for (int i =0;i<size_m;++i) {
        if(c==taille_ligne) {
            cout << endl;
            c = 0;
        }
        if (data[i]) cout << '#';
        else cout << '.';
        ++c;
    }
}

bool valeur_x_y(const matrice_carre& data, int x, int y, int taille_ligne, int taille_colonne){
    return ((0<=x)&&(x<taille_ligne)&&(0<=y)&&(y<taille_colonne)&&(data[y*taille_ligne + x]));
}

int calcul_nb_carr(const matrice_carre& data, int taille_ligne, int taille_colonne){
    int c=0;
    for (int y = 0; y<taille_colonne; ++y){
        for (int x = 0; x<taille_ligne; ++x){
            if (valeur_x_y(data, x, y, taille_ligne, taille_colonne)) {
                for(int t_c = 1; (t_c<(taille_ligne-x))&&(t_c<(taille_colonne-y)); ++t_c){
                    if((valeur_x_y(data,x+t_c,y,taille_ligne, taille_colonne)) && (valeur_x_y(data,x,y+t_c,taille_ligne, taille_colonne))&&(valeur_x_y(data,x+t_c,y+t_c,taille_ligne, taille_colonne))) ++c;
                }
            }
        }
    }
    return c;
}

coo calcul_deplacement(coo arbre_i, coo arbre_j){
    int x = arbre_j.first - arbre_i.first;
    int y = arbre_j.second - arbre_i.second;
    return coo(x,y);
}

coo calcul_deplacement_horaire(coo deplacement){
    return coo(deplacement.second,-deplacement.first);
}

coo deplacer(coo arbre, coo deplacement){
    return coo(arbre.first+deplacement.first,arbre.second+deplacement.second);
}

int calcul_nb_carr_rota(const matrice_carre_coo& data, const matrice_carre& data2, int taille_ligne, int taille_colonne){
    int c=0;
    for (int i = 0; i<data.size(); ++i){
        coo arbre_i = data[i];
        for(int j = 0; j<data.size(); ++j){
            if (j==i) continue;
            coo arbre_j = data[j];
            coo deplacement_a = calcul_deplacement(arbre_i,arbre_j);
            coo deplacement = calcul_deplacement_horaire(deplacement_a);
 
            coo arbre_q = deplacer(arbre_i,deplacement);
            coo arbre_h = deplacer(arbre_j,deplacement);


            if (valeur_x_y(data2,arbre_q.first,arbre_q.second,taille_ligne,taille_colonne) && valeur_x_y(data2,arbre_h.first,arbre_h.second,taille_ligne,taille_colonne)) ++c;
            
        }
    }
    return c/4;
}


int main(int argc, char* argv[]) {
    std::string filename = argv[1];
    int question = stoi(argv[2]);

    matrice d;
    matrice_carre d_o_c;
    matrice_carre_coo d_o_c_c;
    int t_l = 0;
    int t_c = 0;
    pair<int,int> T(0,0);

    T = lire_data(filename, d, d_o_c, d_o_c_c);

    t_l = T.first;
    t_c = T.second;

    //cout << t_l << endl;
    
    //affichage_matrice(d);

    //affichage_matrice_carre(d_o_c,t_l);

    //cout << valeur_x_y(d_o_c, 53, 140, t_l,t_c);

    int nb_carre = 0;
    if (question == 1) nb_carre = calcul_nb_carr(d_o_c, t_l, t_c);
    else nb_carre = calcul_nb_carr_rota(d_o_c_c,d_o_c,t_l,t_c);


    cout << nb_carre << endl;

    return 0;
}