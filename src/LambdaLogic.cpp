#include "LambdaLogic.h"

std::string currentStatementString = "";
LambdaNode* rootNode = {nullptr};
LambdaNode* answerNode = {nullptr};
std::vector<LambdaNode**> redexes;
std::vector<LambdaSlotInfo> slots;
std::vector<std::string> possibleVarNames = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"};
int safeNameNum = 0;
int maxDepth = 5;
int renameTries = 50;

LambdaNode* CreateNode(LambdaNodeType type, const std::string& name) {
    LambdaNode* node = new LambdaNode();
    node->type = type;
    node->name = name;

    if (type == LAMBDA_FUNCTION) {
        node->children.resize(1, nullptr);
    } else if (type == LAMBDA_APPLICATION) {
        node->children.resize(2, nullptr);
    }

    return node;
}

LambdaNode* CloneNode(LambdaNode* node) {
    if (node == nullptr) {
        return nullptr;
    }

    LambdaNode* newNode = CreateNode(node->type, node->name);
    if (node->type == LAMBDA_FUNCTION) {
        newNode->children[0] = CloneNode(node->children[0]);
    } else if (node->type == LAMBDA_APPLICATION) {
        newNode->children[0] = CloneNode(node->children[0]);
        newNode->children[1] = CloneNode(node->children[1]);
    }
    
    return newNode;
}

LambdaNode* WrapNodeIdentity(LambdaNode* node) {
    std::string name = possibleVarNames[Random(0, (int)possibleVarNames.size() - 1)] + std::to_string(safeNameNum);
    safeNameNum++;
    LambdaNode* applicationNode = CreateNode(LAMBDA_APPLICATION, "");
    LambdaNode* functionNode = CreateNode(LAMBDA_FUNCTION, name);
    LambdaNode* variableNode = CreateNode(LAMBDA_VARIABLE, name);
    functionNode->children[0] = variableNode;
    applicationNode->children[0] = functionNode;
    applicationNode->children[1] = node;
    return applicationNode;
}

void WrapDummy() {
    FindSlots();
    if (slots.empty()) return;
    int randIndex = Random(0, (int)slots.size() - 1);
    LambdaNode* A;
    if (slots[randIndex].scope.empty()) {
        std::string name = possibleVarNames[Random(0, (int)possibleVarNames.size() - 1)];
        std::vector<std::string> aScope = {name};
        A = CreateNode(LAMBDA_FUNCTION, name);
        A->children[0] = GenerateNormalNeutral(aScope, maxDepth / 2);
    } else {
        A = GenerateNormalNeutral(slots[randIndex].scope, maxDepth / 2);
    }
    A = WrapNodeIdentity(A);
    if (CoinFlip()) {A = WrapNodeIdentity(A);}
    LambdaNode** slot = slots[randIndex].slot;
    LambdaNode* original = *slot;
    std::string v = possibleVarNames[Random(0, (int)possibleVarNames.size() - 1)] + std::to_string(safeNameNum);
    safeNameNum++;
    LambdaNode* func = CreateNode(LAMBDA_FUNCTION, v);
    func->children[0] = original;
    LambdaNode* app = CreateNode(LAMBDA_APPLICATION, "");
    app->children[0] = func;
    app->children[1] = A;
    *slot = app;
    FindRedexes();
}

void FindSlot(LambdaNode** slot, std::vector<std::string> scope) {
    if (slot == nullptr || *slot == nullptr) {
        return;
    }

    LambdaNode* node = *slot;
    LambdaSlotInfo slotInfo = {};
    slotInfo.slot = slot;
    slotInfo.scope = scope;
    std::vector<std::string> childScope = scope;
    if (node->type == LAMBDA_FUNCTION) {
        childScope.push_back(node->name);
    }
    slots.push_back(slotInfo);

    for (int i = 0; i < (int)node->children.size(); i++) {
        FindSlot(&node->children[i], childScope);
    }
}

void FindSlots() {
    slots.clear();
    FindSlot(&rootNode, {});
}

void WrapIdentity() {
    FindSlots();
    if (slots.empty()) return;
    int randIndex = Random(0, (int)slots.size() - 1);
    LambdaNode** slot = slots[randIndex].slot;
    LambdaNode* original = *slot;
    std::string name = original->name == "" ? (possibleVarNames[Random(0, (int)possibleVarNames.size() - 1)] + std::to_string(safeNameNum)) : (original->name[0] + std::to_string(safeNameNum));
    safeNameNum++;
    LambdaNode* applicationNode = CreateNode(LAMBDA_APPLICATION, "");
    LambdaNode* functionNode = CreateNode(LAMBDA_FUNCTION, name);
    LambdaNode* variableNode = CreateNode(LAMBDA_VARIABLE, name);
    functionNode->children[0] = variableNode;
    applicationNode->children[0] = functionNode;
    applicationNode->children[1] = original;
    *slot = applicationNode;
}

void FindRedex(LambdaNode** slot, std::vector<LambdaNode**>& out) {
    if (slot == nullptr || *slot == nullptr) {
        return;
    }

    LambdaNode* node = *slot;
    if (node->type == LAMBDA_APPLICATION && node->children[0] != nullptr && node->children[0]->type == LAMBDA_FUNCTION) {
        out.push_back(slot); // If node is an application node with a function in its left child, it is a redex, and is added to the list.
    }

    for (int i = 0; i < (int)node->children.size(); i++) {
        FindRedex(&node->children[i], out);
    }
}

void FindRedexes() {
    redexes.clear();
    FindRedex(&rootNode, redexes);
}

bool IsFreeIn(const std::string& name, LambdaNode* node) {
    if (node == nullptr) {
        return false;
    }

    if (node->type == LAMBDA_VARIABLE) {
        return node->name == name; // True if the variable's name is name
    } else if (node->type == LAMBDA_APPLICATION) {
        return IsFreeIn(name, node->children[0]) || IsFreeIn(name, node->children[1]); // True if name exists in either side of application
    } else if (node->type == LAMBDA_FUNCTION) {
        if (node->name == name) {
            return false; // Function name is equal to name, it is shadowed
        } else {
            return IsFreeIn(name, node->children[0]); // Function name is not equal to name, check its body
        }
    }

    return false;
}

LambdaNode* Substitute(LambdaNode* body, const std::string& name, LambdaNode* argument) {
    if (body == nullptr) {
        return nullptr;
    }

    if (body->type == LAMBDA_VARIABLE) {
        if (body->name == name) {
            return CloneNode(argument);
        } else {
            return CloneNode(body);
        }
    } else if (body->type == LAMBDA_APPLICATION) {
        LambdaNode* newApplication = CreateNode(body->type, body->name);
        newApplication->children[0] = Substitute(body->children[0], name, argument);
        newApplication->children[1] = Substitute(body->children[1], name, argument);
        return newApplication;
    } else if (body->type == LAMBDA_FUNCTION) {
        if (body->name == name){ // Shadowing check
            return CloneNode(body);
        }
        if (!IsFreeIn(body->name, argument)) {
            LambdaNode* newFunction = CreateNode(body->type, body->name);
            newFunction->children[0] = Substitute(body->children[0], name, argument);
            return newFunction;
        } else {
            std::string newName = body->name[0] + std::to_string(safeNameNum);
            safeNameNum++;
            LambdaNode* newFunction = CreateNode(body->type, newName);
            LambdaNode* newVariable = CreateNode(LAMBDA_VARIABLE, newName);
            LambdaNode* renamedBody = Substitute(body->children[0], body->name, newVariable);
            newFunction->children[0] = Substitute(renamedBody, name, argument);
            delete renamedBody;
            delete newVariable;
            return newFunction;
        }
    }

    return nullptr;
}

void BetaReduce(LambdaNode** slot) {
    if (slot == nullptr || *slot == nullptr) {
        return;
    }

    LambdaNode* application = *slot;
    LambdaNode* function = application->children[0];
    LambdaNode* argument = application->children[1];
    LambdaNode* result = Substitute(function->children[0], function->name, argument);
    delete application;
    *slot = result;
}

std::string ConvertNodeToString(LambdaNode* node) {
    if (node == nullptr) {
        return "";
    }

    if (node->type == LAMBDA_VARIABLE) {
        return node->name;
    } else if (node->type == LAMBDA_FUNCTION) {
        return "λ" + node->name + "." + (node->children[0] == nullptr ? "?" : ConvertNodeToString(node->children[0]));
    } else if (node->type == LAMBDA_APPLICATION) {
        return "(" +
            (node->children[0] == nullptr ? "?" :
                node->children[0]->type == LAMBDA_FUNCTION ? "(" + ConvertNodeToString(node->children[0]) + ")" : 
                    ConvertNodeToString(node->children[0])) + " " +
                    (node->children[1] == nullptr ? "?" :
                        ConvertNodeToString(node->children[1]))
            + ")";
    }

    return "";
}

void LambdaCleanup() {
    delete rootNode;
    delete answerNode;
    answerNode = nullptr;
    rootNode = nullptr;
    safeNameNum = 0;
    redexes.clear();
    slots.clear();
}

LambdaNode* GenerateNormalNeutral(std::vector<std::string> scope, int depth) {
    if (depth <= 0) {
        return CreateNode(LAMBDA_VARIABLE, scope[Random(0, (int)scope.size() - 1)]);
    }
    int rand = Random(0, 2);
    // Function
    if (rand == 0) {
        std::string parameterName = possibleVarNames[Random(0, (int)possibleVarNames.size() - 1)];
        while (std::find(scope.begin(), scope.end(), parameterName) != scope.end() && renameTries > 0) {
            renameTries--;
            parameterName = possibleVarNames[Random(0, (int)possibleVarNames.size() - 1)];
        }
        renameTries = 50;
        scope.push_back(parameterName);
        LambdaNode* lambda = CreateNode(LAMBDA_FUNCTION, parameterName);
        lambda->children[0] = GenerateNormalNeutral(scope, depth - Random(1, 2));
        return lambda;
    } else if (rand == 1) { // Application
        LambdaNode* application = CreateNode(LAMBDA_APPLICATION, "");
        LambdaNode* var = CreateNode(LAMBDA_VARIABLE, scope[Random(0, (int)scope.size() - 1)]);
        application->children[0] = var;
        application->children[1] = GenerateNormalNeutral(scope, depth - Random(1, 2));
        return application;
    } else { // Variable
        LambdaNode* var = CreateNode(LAMBDA_VARIABLE, scope[Random(0, (int)scope.size() - 1)]);
        return var;
    }
    
    return nullptr;
}

int MinSteps(LambdaNode* node) {
    std::vector<LambdaNode**> original;
    FindRedex(&node, original);
    if ((int)original.size() == 0) {
        return 0;
    }
    int best = 10000;
    for (int i = 0; i < (int)original.size(); i++) {
        LambdaNode* clone = CloneNode(node);
        std::vector<LambdaNode**> inClone;
        FindRedex(&clone, inClone);
        BetaReduce(inClone[i]);
        best = std::min(best, MinSteps(clone));
        delete clone;
    }
    return 1 + best;
}

void GenerateRoot() {
    LambdaCleanup();
    std::string startingChar = possibleVarNames[Random(0, (int)possibleVarNames.size() - 1)];
    LambdaNode* rootLambda = CreateNode(LAMBDA_FUNCTION, startingChar);
    rootLambda->children[0] = GenerateNormalNeutral({startingChar}, maxDepth);
    rootNode = rootLambda;
    answerNode = CloneNode(rootNode);
    for (int i = 0; i < 3; i++) {
        WrapIdentity();
    }
    for (int i = 0; i < 2; i++) {
        WrapDummy();
    }
    FindRedexes();
    currentStatementString = ConvertNodeToString(rootNode);
    //SDL_SetClipboardText(currentStatementString.c_str());
}