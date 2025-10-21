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


std::tuple<int, std::string> SentimentAnalyzer(const std::string& text){
    std::istringstream stream(text);
    std::string word;
    int total = 0;

    while(stream >> word){
        std::transform(word.begin(), word.end(), word.begin(), ::tolower);
        word.erase(std::remove_if(word.begin(), word.end(), ::ispunct), word.end());

        if(lexicon.count(word)){
            total += lexicon[word];
        }
    }
    std::string sentiment = (total > 0) ? "Positive" : (total < 0) ? "Negative" : "Neutral";
    return {total, sentiment};
}


Napi::Value Analyze(const Napi::CallbackInfo& info){
    Napi::Env env = info.Env();

    std::string input = info[0].As<Napi::String>();

    auto [score,sentiment] = SentimentAnalyzer(input);
    // std::string result = (score > 0) ? "Positive" : (score < 0) ? "Negative" : "Neutral";

    Napi::Object result = Napi::Object::New(env);
    result.Set("score", Napi::Number::New(env, score));
    result.Set("sentiment", Napi::String::New(env, sentiment));

    return result;
}


Napi::Object Init(Napi::Env env, Napi::Object exports){
    LoadLexicon("../data/lexicon.txt");
    exports.Set("analyze", Napi::Function::New(env, Analyze));
    return exports;
}

NODE_API_MODULE(sentiment, Init)