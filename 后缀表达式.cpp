#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <algorithm>

using namespace std;

template <class HintType>
class vector {
protected:
    HintType* elem; // 元素数组
    int length;   // 当前长度
    int capacity; // 容量

    // 扩容
    void expand() {
        if (length < capacity) return;
        capacity = max(1, 2 * capacity); // 至少扩容到1，或翻倍
        HintType* oldElem = elem;
        elem = new HintType[capacity];
        for (int i = 0; i < length; i++) {
            elem[i] = oldElem[i];
        }
        delete[] oldElem;
    }

public:

    vector(int c = 10) : length(0), capacity(c) {
        elem = new HintType[capacity];
    }

    // 析构函数
    ~vector() {
        delete[] elem;
    }

    // 获取大小
    int size() const {
        return length;
    }

    // 判空
    bool isEmpty() const {
        return length == 0;
    }

    // 重载 []
    HintType& operator[](int i) {
        return elem[i];
    }

    // 插入元素（0-based 索引）
    void insert(int i, const HintType& e) {
        if (i < 0 || i > length) return; // 索引无效
        expand();
        for (int j = length; j > i; j--) {
            elem[j] = elem[j - 1];
        }
        elem[i] = e;
        length++;
    }

    // 删除指定位置的元素 (Hint中要求的 1-based 索引)
    HintType remove(int i) {
        HintType e = elem[i - 1]; // 1-based 索引转 0-based
        for (int j = i - 1; j < length - 1; j++) {
            elem[j] = elem[j + 1];
        }
        --length;
        return e;
    }
};


template <class HintType>
class stack : public vector<HintType> {
public:

    stack(int c = 10) : vector<HintType>(c) {}

    // 压栈
    void push(const HintType& e) {
        this->insert(this->size(), e);
    }

    // 弹栈
    HintType pop() {
        return this->remove(this->size());
    }

    // 获取栈顶元素
    HintType& top() {
        // operator[] 使用 0-based 索引
        return (*this)[this->size() - 1];
    }
    // isEmpty() 和 size() 从基类继承
};

// 辅助函数获取运算符优先级
int priority(char op) {
    switch (op) {
        case '(': return 0;
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        default:  return -1;
    }
}


void trans(char* infix, char* postfix) {
    stack<char> opStack(50); // 运算符栈
    opStack.push('#'); // 栈底哨兵

    int infixLen = strlen(infix);
    int postIdx = 0; // 后缀表达式字符串的当前索引

    // 从第一个'#'后开始，到最后一个'#'前结束
    for (int i = 1; i < infixLen - 1; ) {
        // 4.1. 如果是数字或小数点
        if (isdigit(infix[i]) || infix[i] == '.') {
            // 读取完整的数字（包括浮点数）
            while (isdigit(infix[i]) || infix[i] == '.') {
                postfix[postIdx++] = infix[i++];
            }
            postfix[postIdx++] = ' '; // 数字后加空格
        }
        // 4.2. 如果是 '('
        else if (infix[i] == '(') {
            opStack.push(infix[i]);
            i++;
        }
        // 4.3. 如果是 ')'
        else if (infix[i] == ')') {
            // 弹出所有运算符，直到遇到 '('
            while (opStack.top() != '(') {
                postfix[postIdx++] = opStack.pop();
                postfix[postIdx++] = ' ';
            }
            opStack.pop(); // 弹出并丢弃 '('
            i++;
        }
        //  如果是运算符 (+, -, *, /)
        else {
            // 弹出所有优先级 >= 当前运算符的栈顶运算符
            while (priority(opStack.top()) >= priority(infix[i])) {
                postfix[postIdx++] = opStack.pop();
                postfix[postIdx++] = ' ';
            }
            // 当前运算符压栈
            opStack.push(infix[i]);
            i++;
        }
    }

    // 遍历结束，弹出栈中所有剩余运算符
    while (opStack.top() != '#') {
        postfix[postIdx++] = opStack.pop();
        postfix[postIdx++] = ' ';
    }

    // 处理字符串末尾
    if (postIdx > 0) {
        postIdx--; // 移除最后一个多余的空格
    }
    postfix[postIdx] = '\0'; // 添加字符串结束符
}


float calculate(char* postfix) {
    stack<float> numStack(50); // 操作数栈
    int len = strlen(postfix);

    for (int i = 0; i < len; ) {
        // 如果是数字
        if (isdigit(postfix[i])) {
            char numBuf[20]; // 临时存放数字字符串
            int nIdx = 0;
            // 读取完整数字（包括浮点数）
            while (isdigit(postfix[i]) || postfix[i] == '.') {
                numBuf[nIdx++] = postfix[i++];
            }
            numBuf[nIdx] = '\0';
            numStack.push(atof(numBuf)); // 转换为 float 并压栈
        }
        //如果是运算符
        else if (postfix[i] == '+' || postfix[i] == '-' || postfix[i] == '*' || postfix[i] == '/') {
            float op2 = numStack.pop();
            float op1 = numStack.pop();
            switch (postfix[i]) {
                case '+': numStack.push(op1 + op2); break;
                case '-': numStack.push(op1 - op2); break;
                case '*': numStack.push(op1 * op2); break;
                case '/': numStack.push(op1 / op2); break;
            }
            i++;
        }
        // 如果是空格，跳过
        else {
            i++;
        }
    }

    return numStack.pop();
}

int main() {
    char infixStr[100];
    // 使用 cin.get 读取一行，避免 gets 的问题
    cin.get(infixStr, 100);

    char postfixStr[200];

    trans(infixStr, postfixStr);

    cout << "转换的后缀表达式为：" << postfixStr << endl;

    float ans = calculate(postfixStr);

    cout << "计算结果为：" << ans << endl;

    return 0;
}