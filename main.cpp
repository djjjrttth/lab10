#include <iostream>
#include <string>
#include <vector>
#include <functional>
using namespace std;



template<class T>
class MyPipeline {
private:
    struct Step {
        string name;
        function<T(T)> func;
    };

    vector<Step> steps;
    
    public:
    
        MyPipeline(){};
        size_t size() const{
            return steps.size();
        }
        bool empty() const {
            if (!size()) return false;
            return true;
        }
        void clear(){
            steps.clear();
        }

        template<class F>
        void addStep(const string& name, F func){
            
            if (name == ""){
                throw invalid_argument("Step name is empty");
            }

            Step st;
            st.name = name;
            st.func = func;

            steps.push_back(st);
        }
        void removeStep(size_t index){
            if (!(0 <= index && index < size())) throw out_of_range("Step index is out of range");

            steps.erase(steps.begin() + index);
        }


        T run(T value) const{
            for (int i = 0; i < size(); i++){
                value = steps[i].func(value);
            }
            return value;
        }

        vector<T> trace(T value) const{
            vector <T> result;
            for (int i = 0; i < size(); i++){
                value = steps[i].func(value);
                result.push_back(value);
            }

            return result;
        }

        friend ostream& operator<<(ostream& o, const MyPipeline<T>& pp){
            o << "Number of steps: " << pp.size() << endl;
            o << "List of steps: " << endl;
            for (int i = 0; i < pp.size(); i++){
                o << i << ") " << pp.steps[i].name << endl;
            }
            return o;
        }

         
    
};


struct FuncMultiFive{
    int operator()(int x){
        return x*5;
    }
};

struct FuncToUpper{
    string operator()(string s){
        for (int i = 0; i < s.size(); i++){
            s[i] = toupper(s[i]);
        }
        return s;
    }
};


struct RemoveLast{
    string operator()(string s){
        string new_str = "";
        for (int i = 0; i < s.size()-1; i++){
            new_str += s[i];
        }
        return new_str;
    }
};



int main(){
    try{

        //6.1
        MyPipeline<int> pp_int;
        pp_int.addStep("+2", [](int x){return x+2;}); // лямбда
        FuncMultiFive f;
        pp_int.addStep("*5", f); // функтор
        pp_int.addStep("//3", [](int x){return x/3;});

        
        cout << pp_int;

        int value = 121;
        int res = pp_int.run(value);
        cout << res << endl;
        
        vector<int> trace_res = pp_int.trace(value);
        cout << "Tracing steps: " << endl;
        for (int i = 0; i < trace_res.size(); i++){
            cout << trace_res[i] << " ";
        }
        cout << endl;

        //6.2

        MyPipeline<string> pp_str;
        RemoveLast rl_func;
        pp_str.addStep("erase last letter", rl_func);
        FuncToUpper upper_func;
        pp_str.addStep("make_letters_upper", upper_func);

        pp_str.addStep("add_letter_a", [](string s){return "a"+s;});

        string s = "qwerty";
        string st = pp_str.run(s);
        cout << st << endl;


        //Exception
        pp_int.removeStep(100);

    } catch(exception& e){
        cerr << "Error: " << e.what() << endl;
    }
    return 0;

}


