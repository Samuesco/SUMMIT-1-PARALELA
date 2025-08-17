#include <iostream>
#include <pthread.h>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <iomanip>  // para setprecision


struct ThreadData {
    unsigned long long Inicio, Fin;
    double result;
};

void* taylor_pthreads(void*arg) {
    ThreadData* data = (ThreadData*)arg;
    double suma = 0.0;
    double sign = (data->Inicio % 2 == 0) ? 1.0 : -1.0;

    for (unsigned long long k = data->Inicio; k < data->Fin; ++k) {
        suma += sign / (2.0 * k + 1.0);
        sign = -sign;
    }
    data->result = suma;
    return nullptr;
}

static double pi_real() {
#ifdef M_PI
    return M_PI;
#else
    return std::acos(-1.0);
#endif
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <iteraciones> <num_hilos>\n";
        return 1;
    }

    unsigned long long iter = std::strtoull(argv[1], nullptr, 10);
    int num_threads = std::atoi(argv[2]);

    pthread_t threads[num_threads];
    ThreadData data[num_threads];

    unsigned long long rangoxhilo = iter / num_threads;

    time_t t0 = std::time(nullptr);
    clock_t c0 = std::clock();

    for (int i = 0; i < num_threads; i++) {
        data[i].Inicio = i * rangoxhilo;
        data[i].Fin = (i == num_threads - 1) ? iter : (i + 1) * rangoxhilo;
        pthread_create(&threads[i], nullptr, taylor_pthreads, &data[i]);
    }

    double total_sum = 0.0;
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], nullptr);
        total_sum += data[i].result;
    }

    double pi_est = 4.0 * total_sum;

    clock_t c1 = std::clock();
    time_t t1 = std::time(nullptr);

    std::cout << "Metodo: Taylor (Leibniz, paralelo con pthreads)\n";
    std::cout << "Iteraciones : " << iter << "\n";
    std::cout << "Hilos       : " << num_threads << "\n";
    std::cout << "PI estimado : "<< std::setprecision(15) << pi_est << "\n";
    std::cout << "PI real     : "<< std::setprecision(15) << pi_real() << "\n";
    std::cout << "Error abs   : " << fabs(pi_est - pi_real()) << "\n";
    std::cout << "CPU time    : " << std::setprecision(15) << (c1 - c0) / (double)CLOCKS_PER_SEC << " s\n";
    std::cout << "Wall time   : " << std::setprecision(15) <<difftime(t1, t0) << " s\n";

    return 0;
}