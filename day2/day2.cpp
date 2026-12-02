#include "utils.hh"

/*
DAY TWO
 red (r), orange (o), yellow (y), green (g), blue (b), and violet (v)
Here are a few more examples:

    A robot with program roygbv would travel a total distance of 11.
    A robot with program vbgyor would travel a total distance of 30.
    A robot with program vvvvvv would travel a total distance of 35.

firstquestion
However, the robot's actual program is much longer. Starting at a red waypoint, what distance would the program cause the robot to travel?

second question 
So, your job is to rearrange the colors in the robot's program so that each color causes the robot to move as far as possible
 Starting at a red waypoint, what distance would the rearranged program cause the robot to travel ?
*/

//tableau couleur - distance entre la couleur n-1 et n
using couleur_distance = vector<pair<char,int>>;

constexpr size_t nb_couleurs = 6;
char couleurs[nb_couleurs] = {'r','o','y','g','b','v'};

map<char,int> map_regle;


bool couleur_valide(char couleur){
    for (size_t i=0;i<nb_couleurs;++i){
        if (couleur == couleurs[i]) return true;
    }
    return false;
}

void remplir_vector_couleurs(couleur_distance& vector_c_d, string filename, char start_couleur){
    pair<char,int> p_first(start_couleur,0);
    vector_c_d.push_back(p_first);
    ifstream fichier(filename, ios::in);{  // on ouvre en lecture
 
        if(fichier)
        {
            char couleur;
            while(fichier.get(couleur))
            {
                if (couleur_valide(couleur)) {
                    //cout << "le char : " << couleur << endl;
                    pair<char,int> p(couleur,0);
                    vector_c_d.push_back(p);
                }
            }
            fichier.close();
        }
        else cerr << "Impossible d'ouvrir le fichier !" << endl;
    }
}

void affichage_vector(const couleur_distance& vector_c_d){
    int size_v = vector_c_d.size();
    for (int i =0;i<size_v;++i) {
        cout << vector_c_d[i].first << " : " << vector_c_d[i].second << endl;
    }
}

void remplir_map_regle(){
    for (size_t i=0;i<nb_couleurs;++i){
        map_regle[couleurs[i]]=i;
    }
}

int calcul_distance(char c_n, char c_n_before){
    int regle_c_n = map_regle[c_n];
    int regle_c_n_before = map_regle[c_n_before];
        
    int result = regle_c_n - regle_c_n_before;
    if (result <= 0) result = nb_couleurs + result;

    return result;

}

void remplir_vector_distance(couleur_distance& vector_c_d,int n){
    if (n != 0){
        char c_n = vector_c_d[n].first;
        char c_n_before = vector_c_d[n-1].first;

        vector_c_d[n].second = calcul_distance(c_n, c_n_before);

        remplir_vector_distance(vector_c_d,n-1);
    }
}

int total_distance(couleur_distance vector_c_d){
    int size_v = vector_c_d.size();
    int result = vector_c_d[0].second;
    for (int i =1;i<size_v;++i) {
        result = result + vector_c_d[i].second;
    }
    return result;
}

void rearranger_vector(couleur_distance& data_vector_c_d_R, couleur_distance& data_vector_c_d, int max_d){
    if(data_vector_c_d.empty()) return;

    int n_choose = 0;
    
    if(data_vector_c_d_R.empty()) {
        data_vector_c_d_R.push_back(data_vector_c_d[n_choose]);
        data_vector_c_d.erase(data_vector_c_d.begin()+n_choose);
        rearranger_vector(data_vector_c_d_R, data_vector_c_d, nb_couleurs);
        return;
    }

    char last_c_R = data_vector_c_d_R[data_vector_c_d_R.size()-1].first;
    char c_n_choose = data_vector_c_d[n_choose].first;

    int distance = calcul_distance(c_n_choose, last_c_R);
        
    if (distance >= max_d) {
        data_vector_c_d_R.push_back(data_vector_c_d[n_choose]);
        data_vector_c_d.erase(data_vector_c_d.begin()+n_choose);
        rearranger_vector(data_vector_c_d_R, data_vector_c_d, nb_couleurs);
        return;
    }

    int size_v = data_vector_c_d.size();
    for (int i =1;i<size_v;++i) {
        n_choose = i;
        char c_n_choose = data_vector_c_d[n_choose].first;
        int distance = calcul_distance(c_n_choose, last_c_R);
        
        if (distance >= max_d) {
            data_vector_c_d_R.push_back(data_vector_c_d[n_choose]);
            data_vector_c_d.erase(data_vector_c_d.begin()+n_choose);
            rearranger_vector(data_vector_c_d_R, data_vector_c_d, nb_couleurs);
            return;
        }
    }
        

    rearranger_vector(data_vector_c_d_R, data_vector_c_d,max_d-1);
}


int main(int argc, char* argv[]) {    
    std::string filename = argv[1];
    
    char start_couleur = argv[2][0];

    int question = stoi(argv[3]);


    couleur_distance data_vector_c_d;

    remplir_vector_couleurs(data_vector_c_d, filename, start_couleur);
    remplir_map_regle();

    couleur_distance data_vector_c_d_R;
    couleur_distance data_vector_c_d_COPIE = data_vector_c_d;
    
    rearranger_vector(data_vector_c_d_R, data_vector_c_d_COPIE, nb_couleurs);
    

    //affichage_vector();

    if(question == 1){

        int size_v = data_vector_c_d.size();

        remplir_vector_distance(data_vector_c_d,size_v-1);

        affichage_vector(data_vector_c_d);

        int result = total_distance(data_vector_c_d);

        cout << result << endl;
    }
    else {

        int size_v = data_vector_c_d_R.size();
        
        remplir_vector_distance(data_vector_c_d_R,size_v-1);
        
        affichage_vector(data_vector_c_d_R);
        
        int result = total_distance(data_vector_c_d_R);
        
        cout << result << endl;

    }
}