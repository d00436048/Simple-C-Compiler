//
// Created by Bridger Hall on 2/3/25.
//

#include "Symbol.h"
#include <string>
#include <vector>
#include <iostream>

#include "Debug.h"

bool SymbolTableClass::Exists(const std::string & s) {
        return std::find_if(mVariables.begin(), mVariables.end(), [&s](const Variable &var){return var.mLabel == s;})
        != mVariables.end();
    }

    void SymbolTableClass::AddEntry(const std::string & s) {
        if (Exists(s)){
            MSG(s << " already exists");
            return;
        } else {
            mVariables.push_back(Variable(s, 0));
        }
    }

    int SymbolTableClass::GetValue(const std::string & s){
        auto it = std::find_if(mVariables.begin(), mVariables.end(),
                               [&s](const Variable &var) { return var.mLabel == s; });

        if (it != mVariables.end()) {
            return it->mValue;
        }

        std::cerr << "Error: Variable '" << s << "' does not exist.\n";
        exit(1);  // Or handle error properly
        }

    void SymbolTableClass::SetValue(const std::string & s, int v) {
            int index = GetIndex((s));
            if (index == -1){MSG("s doesnt exist"); return;}
            mVariables[index].mValue = v;
        }

    int SymbolTableClass::GetIndex(const std::string & s){
        for (size_t i = 0; i < mVariables.size(); i++) {
            if (mVariables[i].mLabel == s) {
                return i;
            }
        }
        return -1;
        }

    size_t SymbolTableClass::GetCount(){
        return mVariables.size();
    }
