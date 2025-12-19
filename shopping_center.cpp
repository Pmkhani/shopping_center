#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include "json.hpp"

using json = nlohmann::json;
using namespace std;j

class ShoppingCart {
private:
    vector<json> cart;

    vector<json> load_cart() {
        ifstream file("cart.json");
        if (!file.is_open())
            return {};
        json data;
        file >> data;
        return data.get<vector<json>>();
    }

    void save_cart() {
        ofstream file("cart.json");
        file << setw(4) << cart;
    }

public:
    ShoppingCart() {
        cart = load_cart();
    }

    void add_item(string name, double price, double weight, int qty = 1) {
        for (auto &item : cart) {
            if (item["name"] == name &&
                item["price"] == price &&
                item["weight"] == weight) {
                item["qty"] = item["qty"].get<int>() + qty;
                save_cart();
                return;
            }
        }
        cart.push_back({
            {"name", name},
            {"price", price},
            {"weight", weight},
            {"qty", qty}
        });
        save_cart();
    }

    void remove_item(string name) {
        cart.erase(
            remove_if(cart.begin(), cart.end(),
                [&](json &item) { return item["name"] == name; }),
            cart.end()
        );
        save_cart();
    }

    void update_qty(string name, int qty) {
        for (auto &item : cart) {
            if (item["name"] == name) {
                item["qty"] = qty;
                break;
            }
        }
        save_cart();
    }

    int compute_shipping(double total_weight) {
        cout << "انتخاب روش حمل (1: پیک سریع, 2: پست): ";
        string method;
        cin >> method;

        int peik_cost = 50000;
        int post_cost = 20000;
        int cost_per_kg = 10000;

        if (method == "1")
            return static_cast<int>(total_weight * cost_per_kg) + peik_cost;
        else if (method == "2")
            return static_cast<int>(total_weight * cost_per_kg) + post_cost;
        else {
            cout << "عدد اشتباهی وارد کردید\n";
            return 0;
        }
    }

    void print_cart() {
        if (cart.empty()) {
            cout << "سبد خرید خالی است.\n";
            return;
        }

        cout << "\nسبد خرید شما:\n";
        cout << left << setw(20) << "نام آیتم"
             << setw(10) << "تعداد"
             << setw(15) << "قیمت واحد"
             << setw(15) << "وزن کل"
             << setw(15) << "قیمت کل" << endl;

        double subtotal = 0, total_weight = 0;

        for (auto &item : cart) {
            int qty = item["qty"];
            double price = item["price"];
            double weight = item["weight"];

            double total_price = price * qty;
            double item_weight = weight * qty;

            subtotal += total_price;
            total_weight += item_weight;

            cout << setw(20) << item["name"]
                 << setw(10) << qty
                 << setw(15) << price
                 << setw(15) << item_weight
                 << setw(15) << total_price << endl;
        }

        int tax = static_cast<int>(subtotal * 0.09);
        int shipping = compute_shipping(total_weight);
        int grand_total = subtotal + tax + shipping;

        cout << "\nجمع کل: " << subtotal << " تومان\n";
        cout << "مالیات: " << tax << " تومان\n";
        cout << "هزینه حمل: " << shipping << " تومان\n";
        cout << "جمع نهایی: " << grand_total << " تومان\n";
    }

    void checkout() {
        print_cart();
        cout << "\nآیا برای پرداخت آماده هستید؟ (بله/خیر): ";
        string confirm;
        cin >> confirm;

        if (confirm == "بله") {
            cout << "پرداخت با موفقیت انجام شد!\n";
            cart.clear();
            save_cart();
        } else {
            cout << "پرداخت لغو شد.\n";
        }
    }
};

int main() {
    ShoppingCart cart;

    while (true) {
        cout << "\n1. افزودن آیتم\n"
             << "2. حذف آیتم\n"
             << "3. تغییر تعداد آیتم\n"
             << "4. مشاهده سبد خرید\n"
             << "5. پرداخت (شبیه‌سازی)\n"
             << "6. خروج\n"
             << "انتخاب: ";

        string choice;
        cin >> choice;

        if (choice == "1") {
            string name;
            double price, weight;
            int qty;

            cout << "نام آیتم: ";
            cin >> name;
            cout << "قیمت: ";
            cin >> price;
            cout << "وزن: ";
            cin >> weight;
            cout << "تعداد: ";
            cin >> qty;

            cart.add_item(name, price, weight, qty);
        }
        else if (choice == "2") {
            string name;
            cout << "نام آیتم برای حذف: ";
            cin >> name;
            cart.remove_item(name);
        }
        else if (choice == "3") {
            string name;
            int qty;
            cout << "نام آیتم: ";
            cin >> name;
            cout << "تعداد جدید: ";
            cin >> qty;
            cart.update_qty(name, qty);
        }
        else if (choice == "4") {
            cart.print_cart();
        }
        else if (choice == "5") {
            cart.checkout();
        }
        else if (choice == "6") {
            cout << "خروج از برنامه...\n";
            break;
        }
        else {
            cout << "گزینه نامعتبر!\n";
        }
    }
    return 0;
}
