#include<napi.h>
#include<string>
#include<fstream>
#include<sstream>
#include<unordered_map>
#include<algorithm>


std::unordered_map<std::string, int> lexicon;


void LoadLexicon(const std::string& filepath){
    std::ifstream file(filepath);
    std::string word;
    int score;

    while(file >> word >> score){
        lexicon[word] = score;
    }
}


int SentimentAnalyzer(const std::string& text){
    std::istringstream stream(text);
    std::string word;
    int total = 0;

    while(stream >> word){
        std::transform(word.begin(), word.end(), word.begin(), ::tolower);

        if(lexicon.count(word)){
            total += lexicon[word];
        }
    }
    return total;
}


Napi::Value Analyze(const Napi::CallbackInfo& info){
    Napi::Env env = info.Env();

    std::string input = info[0].As<Napi::String>();

    int score = SentimentAnalyzer(input);
    std::string result = (score > 0) ? "Positive" : (score < 0) ? "Negative" : "Neutral";

    return Napi::String::New(env, result);
}


Napi::Object Init(Napi::Env env, Napi::Object exports){
    LoadLexicon("data/lexicon.txt");
    exports.Set("analyze", Napi::Function::New(env, Analyze));
    return exports;
}

NODE_API_MODULE(sentiment, Init)