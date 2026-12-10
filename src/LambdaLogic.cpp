#include "LambdaLogic.h"

std::string currentStatementString = "";
LambdaNode* rootNode = {nullptr};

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
    rootNode = nullptr;
}

void TestStatement() {
    LambdaCleanup();

    // Create a variable x and a function x, and attach the variable as the function's child.
    // Create a variable y and an application, then attach the function and y as its two children, in that order.
    // Set root node to the application, and set currentStatementString from the printer.
    LambdaNode* xVar = CreateNode(LAMBDA_VARIABLE, "x");
    LambdaNode* xFunc = CreateNode(LAMBDA_FUNCTION, "x");
    LambdaNode* yVar = CreateNode(LAMBDA_VARIABLE, "y");
    LambdaNode* app = CreateNode(LAMBDA_APPLICATION, "");

    xFunc->children[0] = xVar;
    app->children[0] = xFunc;
    app->children[1] = yVar;
    rootNode = app;
    currentStatementString = ConvertNodeToString(rootNode);
}