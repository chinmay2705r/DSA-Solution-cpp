
class Cashier {
private:
    int n;
    int discount;
    int customer_count;
    int price_map[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customer_count = 0;

        for (int i = 0; i < products.size(); ++i) {
            price_map[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customer_count++;
        double subtotal = 0.0;

        for (int i = 0; i < product.size(); ++i) {
            subtotal += static_cast<double>(price_map[product[i]]) * amount[i];
        }

        if (customer_count % n == 0) {
            subtotal *= (100.0 - discount) / 100.0;
        }

        return subtotal;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */