#include <iostream>
#include <memory>

using namespace std;

class PaymentStrategy {
public:
  virtual void pay(double amount) = 0;

  virtual ~PaymentStrategy() = default;
  /*
  `virtual` -> Enables runtime polymorphism

  `void pay(double amount`) -> Defines the operation

  `= 0` -> Makes it pure virtual

  `virtual ~PaymentStrategy()` -> Enables safe polymorphic destruction

  `= default` -> Lets the compiler generate the destructor
  */
};

class EsewaPayment : public PaymentStrategy {
public:
  void pay(double amount) override {
    cout << "Processing payment of " << amount << " through Esewa." << endl;
  }
};

class KhaltiPayment : public PaymentStrategy {
public:
  void pay(double amount) override {
    cout << "Processing payment of " << amount << " through Khalti." << endl;
  }
};

class UPIPayment : public PaymentStrategy {
public:
  void pay(double amount) override {
    cout << "Processing payment of " << amount << " through UPI." << endl;
  }
};

class PaymentProcessor {
private:
  // Store the selected PaymentStrategy
  std::unique_ptr<PaymentStrategy> paymentStrategy;

public:
  // Constructor to receive a payment strategy
  PaymentProcessor(std::unique_ptr<PaymentStrategy> strategy)
      : paymentStrategy(std::move(strategy)) {}

  // Function to change the payment strategy
  void changePaymentStrategy(std::unique_ptr<PaymentStrategy> strategy) {
    paymentStrategy = std::move(strategy);
  }

  //* `std::move()` itself doesn't move the object. It casts its argument to an
  //* rvalue reference, allowing the move operation to happen.

  void processPayment(double amount) {
    if (!paymentStrategy) {
      throw std::logic_error("No payment strategy selected");
    }

    cout << "Starting payment..." << endl;
    paymentStrategy->pay(amount);
  }
};

/*
 * PaymentProcessor `HAS-A` PaymentStrategy.
 * EsewaPayment `IS-A` PaymentStrategy.
 * KhaltiPayment `IS-A` PaymentStrategy.
 */

int main() {

  // PaymentStrategy *esewa = new EsewaPayment();
  // esewa->pay(1500);

  // PaymentStrategy *khalti = new KhaltiPayment();
  // khalti->pay(2500);

  PaymentProcessor processor(std::make_unique<EsewaPayment>());
  processor.processPayment(1000);

  // Change strategy to Khalti
  processor.changePaymentStrategy(std::make_unique<KhaltiPayment>());
  processor.processPayment(2000);

  // Change strategy to UPI
  processor.changePaymentStrategy(std::make_unique<UPIPayment>());
  processor.processPayment(3000);

  return 0;
}