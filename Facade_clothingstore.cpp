#include <iostream>
#include <string>
#include <locale>
#include <windows.h>

using namespace std;

class ProductCatalog
{
public:
    bool FindItem(const string& itemName, double& outPrice)
    {
        if (itemName == "Сукня")   { outPrice = 1499.0; return true; }
        if (itemName == "Блузка")  { outPrice =  799.0; return true; }
        if (itemName == "Джинси")  { outPrice = 1299.0; return true; }
        if (itemName == "Пальто")  { outPrice = 3499.0; return true; }
        return false; 
    }
};

class SizeChecker
{
public:
    bool IsSizeAvailable(const string& itemName, const string& size)
    {
        if (itemName == "Пальто" && size == "XS") return false;
        return true;
    }
};

class PaymentSystem
{
public:
    bool ProcessPayment(const string& cardNumber, double amount)
    {
        cout << "  [Оплата] Списуємо " << amount
             << " грн з картки *" << cardNumber.substr(cardNumber.size() - 4)
             << "..." << endl;
        return true;
    }
};

class DeliveryService
{
public:
    string ArrangeDelivery(const string& itemName, const string& address)
    {
        cout << "  [Доставка] Передаємо \"" << itemName
             << "\" кур'єру на адресу: " << address << endl;
        return "ТТН-20260515-001";
    }
};

class ClothingStoreFacade
{
private:
    ProductCatalog  catalog;
    SizeChecker     sizeChecker;
    PaymentSystem   payment;
    DeliveryService delivery;

public:
    void BuyItem(const string& itemName,
                 const string& size,
                 const string& cardNumber,
                 const string& address)
    {
        cout << "\n=== Замовлення: " << itemName << " (розмір " << size << ") ===" << endl;

        // 1. Пошук товару
        double price = 0;
        if (!catalog.FindItem(itemName, price))
        {
            cout << "  [!] Товар \"" << itemName << "\" не знайдено в каталозі." << endl;
            return;
        }
        cout << "  [Каталог] Знайдено: " << itemName << " — " << price << " грн" << endl;

        // 2. Перевірка розміру
        if (!sizeChecker.IsSizeAvailable(itemName, size))
        {
            cout << "  [!] Розмір " << size << " наразі відсутній." << endl;
            return;
        }
        cout << "  [Розміри] Розмір " << size << " є в наявності." << endl;

        // 3. Оплата
        if (!payment.ProcessPayment(cardNumber, price))
        {
            cout << "  [!] Помилка оплати. Спробуйте іншу картку." << endl;
            return;
        }

        // 4. Доставка
        string ttn = delivery.ArrangeDelivery(itemName, address);
        cout << "  [OK] Замовлення оформлено! Номер відстеження: " << ttn << endl;
    }

    void CheckPrice(const string& itemName)
    {
        double price = 0;
        if (catalog.FindItem(itemName, price))
            cout << itemName << " коштує " << price << " грн." << endl;
        else
            cout << "Товар \"" << itemName << "\" не знайдено." << endl;
    }
};

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    ClothingStoreFacade store;

    cout << "--- Перевірка цін ---" << endl;
    store.CheckPrice("Сукня");
    store.CheckPrice("Пальто");
    store.CheckPrice("Кросівки");

    store.BuyItem("Сукня", "S", "4111111111111111", "м. Київ, вул. Хрещатик, 1");

    store.BuyItem("Пальто", "XS", "4111111111111111", "м. Львів, вул. Личаківська, 5");

    store.BuyItem("Кросівки", "38", "4111111111111111", "м. Одеса, вул. Дерибасівська, 10");

    return 0;
}