
#include <iostream>
#include <memory>
#include <string>
#include <limits>
#include <iomanip>
#include <stdexcept>
#include <typeinfo>

using namespace std;

// Interface INumber
class INumber {
public:
    virtual ~INumber() = 0;

    virtual void input(istream& in) = 0;
    virtual void output(ostream& out) const = 0;
    virtual string getType() const = 0;
    virtual double getValue() const = 0;

    virtual unique_ptr<INumber> add(const INumber& other) const = 0;
    virtual unique_ptr<INumber> subtract(const INumber& other) const = 0;
    virtual unique_ptr<INumber> multiply(const INumber& other) const = 0;
    virtual unique_ptr<INumber> divide(const INumber& other) const = 0;
};

INumber::~INumber() = default;

// Check integer overflow
int checkedInt(long long value) {
    if (value < numeric_limits<int>::min() ||
        value > numeric_limits<int>::max()) {
        throw overflow_error("Integer overflow!");
    }

    return static_cast<int>(value);
}

// Class Real
class Real : public INumber {
private:
    double value;

public:
    explicit Real(double v = 0.0) : value(v) {}

    void input(istream& in) override {
        cout << "Enter real number: ";

        if (!(in >> value))
            throw runtime_error("Invalid real number!");
    }

    void output(ostream& out) const override {
        out << setprecision(15) << value;
    }

    string getType() const override {
        return "Real (double)";
    }

    double getValue() const override {
        return value;
    }

    unique_ptr<INumber> add(const INumber& other) const override {
        return make_unique<Real>(value + other.getValue());
    }

    unique_ptr<INumber> subtract(const INumber& other) const override {
        return make_unique<Real>(value - other.getValue());
    }

    unique_ptr<INumber> multiply(const INumber& other) const override {
        return make_unique<Real>(value * other.getValue());
    }

    unique_ptr<INumber> divide(const INumber& other) const override {
        double divisor = other.getValue();

        if (divisor == 0.0)
            throw domain_error("Division by zero!");

        return make_unique<Real>(value / divisor);
    }
};

// Class Integer
class Integer : public INumber {
private:
    int value;

public:
    explicit Integer(int v = 0) : value(v) {}

    void input(istream& in) override {
        cout << "Enter integer number: ";

        if (!(in >> value))
            throw runtime_error("Invalid integer number!");
    }

    void output(ostream& out) const override {
        out << value;
    }

    string getType() const override {
        return "Integer (int)";
    }

    double getValue() const override {
        return static_cast<double>(value);
    }

    unique_ptr<INumber> add(const INumber& other) const override {
        const Integer* p = dynamic_cast<const Integer*>(&other);

        if (p != nullptr) {
            long long result =
                static_cast<long long>(value) + p->value;

            return make_unique<Integer>(checkedInt(result));
        }

        return make_unique<Real>(value + other.getValue());
    }

    unique_ptr<INumber> subtract(const INumber& other) const override {
        const Integer* p = dynamic_cast<const Integer*>(&other);

        if (p != nullptr) {
            long long result =
                static_cast<long long>(value) - p->value;

            return make_unique<Integer>(checkedInt(result));
        }

        return make_unique<Real>(value - other.getValue());
    }

    unique_ptr<INumber> multiply(const INumber& other) const override {
        const Integer* p = dynamic_cast<const Integer*>(&other);

        if (p != nullptr) {
            long long result =
                static_cast<long long>(value) * p->value;

            return make_unique<Integer>(checkedInt(result));
        }

        return make_unique<Real>(value * other.getValue());
    }

    unique_ptr<INumber> divide(const INumber& other) const override {
        const Integer* p = dynamic_cast<const Integer*>(&other);

        if (p != nullptr) {
            if (p->value == 0)
                throw domain_error("Division by zero!");

            return make_unique<Integer>(value / p->value);
        }

        double divisor = other.getValue();

        if (divisor == 0.0)
            throw domain_error("Division by zero!");

        return make_unique<Real>(value / divisor);
    }
};

// Display object information
void printNumber(const INumber& number) {
    cout << "Actual object type: " << number.getType() << endl;

    cout << "Value: ";
    number.output(cout);

    cout << endl;
}

// Execute arithmetic operation
template <typename Operation>
void executeOperation(const string& name, Operation operation) {
    cout << "\n" << name << endl;

    try {
        unique_ptr<INumber> result = operation();
        printNumber(*result);
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// Demonstrate polymorphism
void demonstrateArithmetic(
    INumber* first,
    INumber* second,
    const string& description
) {
    cout << "\n====================================\n";
    cout << description << endl;
    cout << "====================================\n";

    executeOperation("Addition (+)", [first, second]() {
        return first->add(*second);
        });

    executeOperation("Subtraction (-)", [first, second]() {
        return first->subtract(*second);
        });

    executeOperation("Multiplication (*)", [first, second]() {
        return first->multiply(*second);
        });

    executeOperation("Division (/)", [first, second]() {
        return first->divide(*second);
        });
}

// Main function
int main() {
    try {
        Integer int1, int2;
        Real real1, real2;

        // Interface pointers
        INumber* pInt1 = &int1;
        INumber* pInt2 = &int2;
        INumber* pReal1 = &real1;
        INumber* pReal2 = &real2;

        cout << "========== INPUT DATA ==========\n";

        cout << "\nFirst integer:\n";
        pInt1->input(cin);

        cout << "\nSecond integer:\n";
        pInt2->input(cin);

        cout << "\nFirst real number:\n";
        pReal1->input(cin);

        cout << "\nSecond real number:\n";
        pReal2->input(cin);

        // Array of polymorphic objects
        INumber* objects[] = {
            pInt1, pInt2, pReal1, pReal2
        };

        cout << "\n========== POLYMORPHIC OBJECTS ==========\n";

        for (int i = 0; i < 4; i++) {
            cout << "\nObject " << i + 1 << ":\n";

            cout << "RTTI type: "
                << typeid(*objects[i]).name() << endl;

            printNumber(*objects[i]);
        }

        // Arithmetic operations
        demonstrateArithmetic(
            pInt1, pInt2,
            "INTEGER + INTEGER"
        );

        demonstrateArithmetic(
            pReal1, pReal2,
            "REAL + REAL"
        );

        demonstrateArithmetic(
            pInt1, pReal1,
            "INTEGER + REAL"
        );

        cout << "\n========== PROGRAM FINISHED ==========\n";
    }
    catch (const exception& e) {
        cerr << "\nError: " << e.what() << endl;
        return 1;
    }

    return 0;
}
3