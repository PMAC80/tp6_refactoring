#include <iostream>
#include <string>
#include <vector>

// ===================================================================
// 1. Encapsulación de campo
// Antes: class A { public: int var; };
// -------------------------------------------------------------------
class A {
private:
    int var;

public:
    int getVar() const { return var; }
    void setVar(int value) { var = value; }
};

// ===================================================================
// 2. Generalización de tipos
// Basado en el diagrama: Animal → Perro, Gato
// -------------------------------------------------------------------
class Animal {
protected:
    std::string name;

public:
    Animal(const std::string& n) : name(n) {}
    
    // Método común movido a la clase base
    void makeSound() const {
        // Este método puede ser override en hijos si es necesario
        // Aquí dejamos comportamiento genérico o lo hacemos virtual
    }

    virtual void speak() const = 0; // interfaz común
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    Dog(const std::string& n) : Animal(n) {}
    
    void speak() const override {
        std::cout << name << " says: Woof!" << std::endl;
    }
};

class Cat : public Animal {
public:
    Cat(const std::string& n) : Animal(n) {}
    
    void speak() const override {
        std::cout << name << " says: Meow!" << std::endl;
    }
};

// ===================================================================
// 3. Extract Method
// Antes: printOwing con lógica de impresión incrustada
// -------------------------------------------------------------------
class Customer {
    std::string name;
public:
    Customer(const std::string& n) : name(n) {}

    void printOwing(double amount) const {
        printBanner();
        printDetails(amount);
    }

private:
    void printBanner() const {
        std::cout << "*****************************" << std::endl;
        std::cout << "***** Customer Owed *****" << std::endl;
        std::cout << "*****************************" << std::endl;
    }

    void printDetails(double amount) const {
        std::cout << "name: " << name << std::endl;
        std::cout << "amount: " << amount << std::endl;
    }
};

// ===================================================================
// 4. Inline Method
// Antes: getRating() llama a moreThanFiveLateDeliveries()
// -------------------------------------------------------------------
class Order {
    int numberOfLateDeliveries;

public:
    Order(int late) : numberOfLateDeliveries(late) {}

    int getRating() const {
        // Inlined: el cuerpo es más claro que el nombre del método auxiliar
        return (numberOfLateDeliveries > 5) ? 2 : 1;
    }
};

// ===================================================================
// 5. Inline Temp (Eliminar variable temporal innecesaria)
// Antes: double basePrice = anOrder.basePrice(); return (basePrice > 1000);
// -------------------------------------------------------------------
class OrderPrice {
    double basePriceValue;

public:
    OrderPrice(double price) : basePriceValue(price) {}

    double basePrice() const { return basePriceValue; }

    bool isEligibleForDiscount() const {
        // Inline temp: se elimina la variable intermedia
        return basePrice() > 1000.0;
    }
};

// ===================================================================
// 6. Introduce Explaining Variable
// Antes: condición compleja sin nombres claros
// -------------------------------------------------------------------
bool shouldApplySpecialRendering(
    const std::string& platform,
    const std::string& browser,
    bool wasInitialized,
    int resize
) {
    // Variables explicativas para clarificar la lógica
    const bool isMacOs = (platform.find("MAC") != std::string::npos);
    const bool isIEBrowser = (browser.find("IE") != std::string::npos);
    const bool isResizing = (resize > 0);

    return isMacOs && isIEBrowser && wasInitialized && isResizing;
}

// ===================================================================
// Ejemplo de uso (opcional para pruebas)
// -------------------------------------------------------------------
int main() {
    // 1. Encapsulación
    A obj;
    obj.setVar(42);
    std::cout << "Valor: " << obj.getVar() << std::endl;

    // 2. Generalización
    Dog dog("Buddy");
    Cat cat("Whiskers");
    dog.speak();
    cat.speak();

    // 3. Extract Method
    Customer cust("Alice");
    cust.printOwing(150.0);

    // 4. Inline Method
    Order order(6);
    std::cout << "Rating: " << order.getRating() << std::endl;

    // 5. Inline Temp
    OrderPrice op(1200.0);
    std::cout << "Discount eligible: " << op.isEligibleForDiscount() << std::endl;

    // 6. Explaining Variable
    bool render = shouldApplySpecialRendering("MACOSX", "IE11", true, 10);
    std::cout << "Special render: " << render << std::endl;

    return 0;
}