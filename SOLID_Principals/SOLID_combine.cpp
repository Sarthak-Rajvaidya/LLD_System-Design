#include<iostream>
#include<vector>
#include<string>

using namespace std;

class Movie{
public:
    int MovieID;
    string Moviename;
    string genere;
    int duration;

    Movie(int id,string name,string g,int d){
        MovieID=id;
        Moviename=name;
        genere=g;
        duration=d;
    }

    void DisplayMovie(){
        cout<<"movieId : "<<MovieID<<endl;
        cout<<"Moviename : "<<Moviename<<endl;
        cout<<"Movie genere : "<<genere<<endl;
        cout<<"Movie Duration : "<<duration<<endl;

    }

};

class Moviemanager{
private:
    vector<Movie>movies;
public:
    void addmovie(Movie movie){
        movies.push_back(movie);
    }
    void DisplayMovie(){
        cout<<"\n Available movies : ";
        int n = movies.size();

        for(int i =0;i<n;i++){
            cout<<i+1<<"."<<movies[i].Moviename<<endl;

        }
    }

    void searchMovie(string name){
        bool found = false;

        for(int i =0;i<movies.size();i++){
            if(movies[i].Moviename==name){
                cout<<"Movie is founded : ";
                movies[i].DisplayMovie();
                found = true;
                break;

            }
        }
        if(!found){
            cout<<"Movie not found : "<<endl;

        }

    }

};


int main(){

    Moviemanager manager;

    Movie movie1(101,"Chhava","action",240);
    Movie movie2(102,"Intersetllar","Action",235);
    Movie movie3(103,"Dhurnadar","Action",345);

    manager.addmovie(movie1);
    manager.addmovie(movie2);
    manager.addmovie(movie3);





    cout << "===== BOOK MY SHOW =====" << endl;

    manager.DisplayMovie();

    string name;
    cout<<"\n Enter movies to search : ";
    getline(cin,name);
    manager.searchMovie(name);
    return 0;





    return 0;
}