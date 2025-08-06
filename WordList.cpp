#include <iostream>
#include "WordList.h"
#include <cctype>
#include <algorithm>
#include <cmath>
using namespace std;
bool isAllLowercase(const std::string& word) {
    for (char c : word) {
        if (!islower(c)) {
            return false;
        }
    }
    return true;
}

WordList::WordList(std::istream& stream){
    string word;
    while(getline(stream, word)){
        if(!word.empty()&&isAllLowercase(word)){
            mWords.push_back(word);
        }

    }

}


Heap WordList::correct(const std::vector<Point>& points, size_t maxcount, float cutoff) const{
    Heap result(maxcount);
    for(size_t i = 0; i < mWords.size(); i++){
        if(mWords[i].length() ==  points.size()){
            vector<Point> letters(points.size());
            for(char c: mWords[i]){
                c= tolower(c);
                letters.push_back(QWERTY[c-'a']);
            }
            float sum = 0;
            for(size_t i =0; i< points.size();i++){
                float dx = letters[i].x - points[i].x;
                float dy = letters[i].y - points[i].y;
                float d =  sqrt(dx*dx + dy*dy);      
                float s = 1/(10*d*d + 1);
                sum += s;
            } 
            float score = sum/points.size();
            if(score >= cutoff){
                if(result.count()<result.capacity()){
                    result.push(mWords[i],score);
                }
                else{
                    if(score > result.top().score){
                        result.pushpop(mWords[i], score);
                    }
                }
            }


            
            
        }
    }
    return result;
    
    
}