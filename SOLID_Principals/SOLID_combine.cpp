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


int main(){

    Movie movie1(101,"Chhava","action",240);
    Movie movie2(102,"Intersetllar","Action",235);
    Movie movie3(103,"Dhurnadar","Action",345);


    cout << "===== BOOK MY SHOW =====" << endl;

    cout << "\nAvailable Movies:\n" << endl;

    movie1.DisplayMovie();
    cout<<endl;

    movie2.DisplayMovie();
    cout<<endl;

    movie3.DisplayMovie();
    cout<<endl;





    return 0;
}