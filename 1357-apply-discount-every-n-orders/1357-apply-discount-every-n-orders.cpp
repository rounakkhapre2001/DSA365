class Cashier {
private:
    int n;
    int discount;
    int orderCount;
    int priceMap[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->orderCount = 0;
        memset(priceMap, 0, sizeof(priceMap));
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        ++orderCount;
        long long subtotal = 0;
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += 1LL * priceMap[product[i]] * amount[i];
        }

        double total = static_cast<double>(subtotal);
        if (orderCount % n == 0) {
            total = total * (100.0 - discount) / 100.0;
        }
        return total;
    }
};