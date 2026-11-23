#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;


class Facade {
public:
    Facade(string material, double pricePerM2, double w, double h)
        : material_(move(material)), pricePerM2_(pricePerM2), w_(w), h_(h) {}
    virtual ~Facade() = default;

    virtual string type() const = 0;
    double area() const { return w_ * h_; }
    double cost() const { return area() * pricePerM2_; }

    void print(int n) const {
        cout << n << ". " << type() << ", " << material_ << ", "
             << fixed << setprecision(2)
             << w_ << " x " << h_ << " м (" << area() << " кв.м), "
             << cost() << " грн\n";
    }
protected:
    string material_;
    double pricePerM2_, w_, h_;
};

class SolidFacade : public Facade {
public:
    using Facade::Facade;
    string type() const override { return "Суцільний фасад"; }
};
class ShowcaseFacade : public Facade {
public:
    using Facade::Facade;
    string type() const override { return "Вітрина (фасад з отвором для скла)"; }
};

class FilmSolid : public SolidFacade {
public: FilmSolid(double w, double h) : SolidFacade("Плівка", 450, w, h) {}
};
class FilmShowcase : public ShowcaseFacade {
public: FilmShowcase(double w, double h) : ShowcaseFacade("Плівка", 450, w, h) {}
};
class PaintedSolid : public SolidFacade {
public: PaintedSolid(double w, double h) : SolidFacade("Фарбований", 700, w, h) {}
};
class PaintedShowcase : public ShowcaseFacade {
public: PaintedShowcase(double w, double h) : ShowcaseFacade("Фарбований", 700, w, h) {}
};
class PlasticSolid : public SolidFacade {
public: PlasticSolid(double w, double h) : SolidFacade("Пластик", 550, w, h) {}
};
class PlasticShowcase : public ShowcaseFacade {
public: PlasticShowcase(double w, double h) : ShowcaseFacade("Пластик", 550, w, h) {}
};

class FacadeFactory {
public:
    virtual ~FacadeFactory() = default;
    virtual unique_ptr<Facade> createSolid(double w, double h) const = 0;
    virtual unique_ptr<Facade> createShowcase(double w, double h) const = 0;
    virtual string materialName() const = 0;
};

class FilmFactory : public FacadeFactory {
public:
    unique_ptr<Facade> createSolid(double w, double h) const override
        { return make_unique<FilmSolid>(w, h); }
    unique_ptr<Facade> createShowcase(double w, double h) const override
        { return make_unique<FilmShowcase>(w, h); }
    string materialName() const override { return "Плівка"; }
};
class PaintedFactory : public FacadeFactory {
public:
    unique_ptr<Facade> createSolid(double w, double h) const override
        { return make_unique<PaintedSolid>(w, h); }
    unique_ptr<Facade> createShowcase(double w, double h) const override
        { return make_unique<PaintedShowcase>(w, h); }
    string materialName() const override { return "Фарбований"; }
};
class PlasticFactory : public FacadeFactory {
public:
    unique_ptr<Facade> createSolid(double w, double h) const override
        { return make_unique<PlasticSolid>(w, h); }
    unique_ptr<Facade> createShowcase(double w, double h) const override
        { return make_unique<PlasticShowcase>(w, h); }
    string materialName() const override { return "Пластик"; }
};

class Order {
public:
    void add(unique_ptr<Facade> f) { items_.push_back(move(f)); }
    double total() const {
        double s = 0;
        for (auto& f : items_) s += f->cost();
        return s;
    }
    bool empty() const { return items_.empty(); }
    void print() const {
        cout << "\n===== ЗАМОВЛЕННЯ =====\n";
        int n = 1;
        for (auto& f : items_) f->print(n++);
        cout << "Разом до сплати: " << fixed << setprecision(2) << total() << " грн\n";
    }
    void printLast() const {
    if (!items_.empty()) items_.back()->print(items_.size());
}
private:
    vector<unique_ptr<Facade>> items_;
};


class OrderBuilder {
public:
    explicit OrderBuilder(const FacadeFactory& factory) : factory_(factory) { reset(); }
    void reset() { order_ = make_unique<Order>(); }
    OrderBuilder& addSolid(double w, double h)
        { order_->add(factory_.createSolid(w, h)); return *this; }
    OrderBuilder& addShowcase(double w, double h)
        { order_->add(factory_.createShowcase(w, h)); return *this; }
    unique_ptr<Order> getOrder() {
        auto result = move(order_);
        reset();
        return result;
    }
    void printLast() const { order_->printLast(); }
private:
    const FacadeFactory& factory_;
    unique_ptr<Order> order_;
};

static double readPositive(const string& prompt) {
    double v;
    while (true) {
        cout << prompt;
        if (cin >> v && v > 0) return v;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Введіть додатне число!\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    cout << "Матеріал: 1 - Плівка (450 грн/кв.м), 2 - Фарбований (700), 3 - Пластик (550)\n";
    int m = 0;
    while (m < 1 || m > 3) {
        cout << "Ваш вибір: ";
        if (!(cin >> m)) { cin.clear(); cin.ignore(10000, '\n'); }
    }

    unique_ptr<FacadeFactory> factory;
    if (m == 1) factory = make_unique<FilmFactory>();
    else if (m == 2) factory = make_unique<PaintedFactory>();
    else factory = make_unique<PlasticFactory>();

    OrderBuilder builder(*factory);
    cout << "Замовлення на матеріал: " << factory->materialName() << "\n";

    int c = -1;
    while (c != 0) {
        cout << "\n1 - додати суцільний, 2 - додати вітрину, 0 - завершити: ";
        if (!(cin >> c)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        if (c == 1 || c == 2) {
            double w = readPositive("Ширина (м): ");
            double h = readPositive("Висота (м): ");
            if (c == 1) builder.addSolid(w, h);
            else builder.addShowcase(w, h);
            builder.printLast();
        }
    }

    auto order = builder.getOrder();
    if (order->empty()) cout << "Замовлення порожнє.\n";
    else order->print();
    return 0;
}
