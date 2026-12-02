#include "utils.hh"

 
/*
DAY ONE :
firstquestion : 
In this list, the three most common IDs are 76, 57, and 43. Surely, these are the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs together gives 186276.)

Analyze your list of IDs. What do you get if you multiply together the three IDs which appear most often?

secondquestion :
That worked perfectly! The Elves quickly locate all the contraptions, apparatuses, and gizmos they need.

While they're loaded onto the train, you go to help the Elves looking for the remaining three types of things they need: thingamabobs, thingamajigs, and screws. One of the Elves vaguely recalls her grandfather complaining about how he had to walk all the way across the shed every time he needed a thingamajig, thingamabob, or a screw, since there were always so few containers of each.

This time, you'll need to identify the three least common IDs in the list. In the example list above, the three least common IDs are 45, 78, and 55; these multiply together to produce 193050.

Analyze your list of IDs again. What do you get if you multiply together the three IDs which appear least often?
*/


int* data_int = new int[10000]{ 0 };

map<int, int> data_int_nbr;

vector<pair<int,int>> vector_data_int_nbr;

//on return la size
int lire_data(string filename, int* tab_num){

    int size = 0;
    ifstream fichier(filename, ios::in);{  // on ouvre en lecture
 
        if(fichier)
        {
            string ligne;
            while(getline(fichier, ligne))  // tant que l'on peut mettre la ligne dans "contenu"
            {
                //cout << "la ligne : " << ligne << endl;  // on l'affiche
                tab_num[size]=stoi(ligne);
                //cout << "le nombre : "<<tab_num[size] << endl;
                ++size;
            }
            fichier.close();
        }
        else cerr << "Impossible d'ouvrir le fichier !" << endl;
    }
    return size;
}

void swap(int* tab_num, int emplacement1, int emplacement2){
    int t = tab_num[emplacement1];
    tab_num[emplacement1]=tab_num[emplacement2];
    tab_num[emplacement2]=t;
}

void remplir_map(int* tab_num, int size){
    for(int i=0; i<size; ++i){
        if (data_int_nbr.contains(tab_num[i])) data_int_nbr[tab_num[i]]+=1;
        else data_int_nbr[tab_num[i]]=1;
    }
}

void affichage_map(){
    for (const auto& [cle, valeur] : data_int_nbr) {
        //std::cout << cle << " : " << valeur << '\n';
    }
}   

void remplir_vector(){
    for(const auto& [cle, valeur] : data_int_nbr){
        pair<int,int> p(cle, valeur);
        vector_data_int_nbr.push_back(p);
    }
}

void affichage_vector(){
    int size_v = vector_data_int_nbr.size();
    for (int i =0;i<size_v;++i) {
        cout << vector_data_int_nbr[i].first << " : " << vector_data_int_nbr[i].second << endl;
    }
}

bool comp_pair(pair<int,int> p1, pair<int,int> p2){
    return p1.second > p2.second;
}

void sort_vector(){
    sort(vector_data_int_nbr.begin(),vector_data_int_nbr.end(),comp_pair);
}

vector<int> id_more(int x){
    vector<int> result;
    for (int i =0;i<x;++i) {
        result.push_back(vector_data_int_nbr[i].first);
    }
    return result;
}

vector<int> id_less(int x){
    vector<int> result;
        for (int i =0;i<x;++i) {
        result.push_back(vector_data_int_nbr[vector_data_int_nbr.size()-i-1].first);
    }
    return result;
}

void affichage_vector_2(vector<int> v){
    int size_v = v.size();
    for (int i =0;i<size_v;++i) {
        cout << v[i]<< endl;
    }
}

int multiply_vec(vector<int> v){
    int result = v[0];
    int size_v = v.size();
    for (int i =1;i<size_v;++i) {
        result = result * v[i];
    }
    return result;
}

int main(int argc, char* argv[]) {
    std::string filename = argv[1];
    int question = stoi(argv[2]);
    

    int size = lire_data(filename, data_int);

    remplir_map(data_int, size);

    //affichage_map();

    remplir_vector();

    //affichage_vector();

    sort_vector();

    //affichage_vector();
    vector<int> result_vector;

    if (question == 1){result_vector = id_more(3); }
    else result_vector = id_less(3);

    affichage_vector_2(result_vector);

    int true_result = multiply_vec(result_vector);

    cout << true_result << endl;
    
    return 0;
}
