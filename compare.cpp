#include <iostream>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <pthread.h>


using namespace std;

long long total_tosses = 0;
long long total_inside = 0;
int thread_count;
pthread_mutex_t mutex_inside;

double calcularError(double estimado) {
    return fabs(estimado - M_PI);
}

double medirTiempo(double (*funcion)(), long long tosses, double &resultado, int func) {
    clock_t start_cpu = clock();    // Tiempo de CPU
    time_t start_real = time(NULL); // Tiempo de reloj

    resultado = funcion();

    clock_t end_cpu = clock();
    time_t end_real = time(NULL);

    double tiempo_cpu = (double)(end_cpu - start_cpu) / CLOCKS_PER_SEC;
    double tiempo_real = difftime(end_real, start_real);

    cout << "Tiempo CPU: " << tiempo_cpu << " s, Tiempo Real: " << tiempo_real << " s" << endl;
    return tiempo_cpu;
}


void* monte_carlo_pi(void* rank) {
    long my_rank = (long) rank;
    long long my_tosses = total_tosses / thread_count;
    long long my_inside = 0;

    unsigned int seed = time(NULL) + my_rank;

    for (long long i = 0; i < my_tosses; i++) {
        double x = (double) rand_r(&seed) / RAND_MAX * 2.0 - 1.0;
        double y = (double) rand_r(&seed) / RAND_MAX * 2.0 - 1.0;
        if (x * x + y * y <= 1) {
            my_inside++;
        }
    }

    pthread_mutex_lock(&mutex_inside);
    total_inside += my_inside;
    pthread_mutex_unlock(&mutex_inside);

    return NULL;
}




double threadsMonte() {
    pthread_t threads[thread_count];
    pthread_mutex_init(&mutex_inside, NULL);

    for (long t = 0; t < thread_count; t++) {
        pthread_create(&threads[t], NULL, monte_carlo_pi, (void*) t);
    }

    for (int t = 0; t < thread_count; t++) {
        pthread_join(threads[t], NULL);
    }
    double pi_estimate = 4.0 * total_inside / total_tosses;

    pthread_mutex_destroy(&mutex_inside);

    return pi_estimate;
}




double monteCarloSecuencial() {
    long long inside = 0;
    unsigned int seed = time(NULL);

    for (long long i = 0; i < total_tosses; i++) {
        double x = (double) rand_r(&seed) / RAND_MAX * 2.0 - 1.0;
        double y = (double) rand_r(&seed) / RAND_MAX * 2.0 - 1.0;
        if (x * x + y * y <= 1) {
            inside++;
        }
    }
    return 4.0 * inside / total_tosses;
}






int main(int argc, char* argv[]) {
    int func = 0;
    thread_count = atoi(argv[1]);
    total_tosses = atoll(argv[2]);

    cout << "Comparando M  todos de Calculo de Pi\n";
    cout << "------------------------------------\n";

    // Evaluar Monte Carlo Secuencial
    double pi_secuencial;
    cout << "Ejecutando m  todo secuencial..." << endl;
    double tiempo_secuencial = medirTiempo(monteCarloSecuencial,total_tosses, pi_secuencial, func);
    cout << "Pi Secuencial: " << pi_secuencial << ", Error: " << calcularError(pi_secuencial) << endl;

    func = 1;
    // Ejecutar Monte Carlo Paralelo usando system()
    cout << "\nEjecutando m  todo paralelo..." << endl;
    double piParalelo;
    double tiempo_paralelo = medirTiempo(threadsMonte, total_tosses, piParalelo,func);
    cout << "Pi paralelo: " << piParalelo << ", Error: " << calcularError(piParalelo) << endl;


    // Comparaci  n de Speedup
    cout << "Speedup (secuencial/paralelo): " << tiempo_secuencial / tiempo_paralelo << endl;

    return 0;
}
