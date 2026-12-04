#include <atomic>
#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>
#include <mutex>


class MyMutex {
private:
	std::atomic<bool> locked = false;

public:
	void lock() {
		bool expected = false;

		while (!locked.compare_exchange_strong(expected, true)) {
			expected = false;
			std::this_thread::yield();
		}
	}

	void unlock() {
		locked.store(false);
	}
};



MyMutex m;

int dish[3];
int eaten[3];

int gluttony;
int efficiency_factor;

int turn;
bool running;

std::chrono::steady_clock::time_point start;

bool check_stop() {
    if (!running)
        return true;

    if (std::chrono::steady_clock::now() - start
        >= std::chrono::seconds(5)) {

        std::cout << "Кук уволился сам\n";
        running = false;
        return true;
    }

    return false;
}

void cook() {
    while (true) {
        bool cooked = false;

        {
            std::lock_guard<MyMutex> lock(m);

            if (check_stop())
                return;

            if (turn == 0) {
                for (int i = 0; i < 3; i++)
                    dish[i] += efficiency_factor / 3;

                turn = 1;
                cooked = true;
            }
        }

        if (cooked)
            std::this_thread::sleep_for(
                std::chrono::milliseconds(10)
            );
        else
            std::this_thread::yield();
    }
}

void eat(int id) {
    while (true) {
        {
            std::lock_guard <MyMutex> lock(m);

            if (check_stop())
                return;

            if (turn == id + 1) {

                if (eaten[id] <= 10000) {
                    int amount = std::min(gluttony, dish[id]);

                    dish[id] -= amount;
                    eaten[id] += amount;

                    if (dish[id] == 0) {
                        std::cout << "Кука уволили\n";
                        running = false;
                        return;
                    }
                }

                if (eaten[0] > 10000 &&
                    eaten[1] > 10000 &&
                    eaten[2] > 10000) {

                    std::cout << "Кук не получил зарплату\n";
                    running = false;
                    return;
                }

                turn = (turn + 1) % 4;
            }
        }

        std::this_thread::yield();
    }
}

void run(int g, int e) {
    gluttony = g;
    efficiency_factor = e;

    for (int i = 0; i < 3; i++) {
        dish[i] = 3000;
        eaten[i] = 0;
    }

    turn = 0;
    running = true;

    std::cout << "\ngluttony = " << gluttony
        << ", efficiency_factor = "
        << efficiency_factor << '\n';

    start = std::chrono::steady_clock::now();

    std::thread c(cook);

    std::thread f1(eat, 0);
    std::thread f2(eat, 1);
    std::thread f3(eat, 2);

    c.join();
    f1.join();
    f2.join();
    f3.join();

    for (int i = 0; i < 3; i++) {
        std::cout << "Толстяк " << i + 1
            << ": съел " << eaten[i]
            << ", осталось " << dish[i]
            << '\n';
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    run(110, 30);
    run(100, 300);
    run(1, 3);

    return 0;
}