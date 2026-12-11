#ifndef NEURAL_H
#define NEURAL_H

#include <stdbool.h>

typedef enum
{
    SIGMOID,
    RELU,
    TANH,
    LEAKY_RELU,
    LINEAR
} ACTIVATION;

typedef struct neuron
{
    float *weights;
    unsigned int weights_count;
    float bias;
    float output;
    ACTIVATION activation;
} Neuron;

typedef struct layer
{
    Neuron *neurons;
    unsigned int neurons_count;
} Layer;

typedef struct network
{
    Layer *layers;
    unsigned int layers_count;
    unsigned int inputs_count;
} Network;

typedef struct individual
{
    Network *network;
    float fitness;
} Individual;

typedef struct population
{
    Individual *individuals;
    unsigned int individuals_count;
    unsigned int generation;
    float mutation_rate;
    float mutation_strength;
} Population;

bool initNeuron(Neuron *n, unsigned int weights_count, ACTIVATION activation);
bool initLayer(Layer *l, unsigned int neurons_count, unsigned int inputs_count, ACTIVATION activation);
bool initIndividual(Individual *ind, unsigned int inputs_count, unsigned int layers_count, unsigned int *neurons_per_layer, ACTIVATION *activations);
Network *createNetwork(unsigned int inputs_count, unsigned int layers_count, unsigned int *neurons_per_layer, ACTIVATION *activations);
Population *createPopulation(unsigned int individuals_count, unsigned int inputs_count, unsigned int layers_count, unsigned int *neurons_per_layer, ACTIVATION *activations, float mutation_rate, float mutation_strength);
void freeNeuron(Neuron *neuron);
void freeLayer(Layer *layer);
void freeNetwork(Network *network);
void freeIndividual(Individual *individual);
void freePopulation(Population *population);

float activate(ACTIVATION activation, float x);
void forwardNeuron(Neuron *neuron, float *inputs);
void forwardLayer(Layer *layer, float *inputs);
void forwardNetwork(Network *network, float *inputs);

void applyMutation(Individual *individual, float mutation_rate, float mutation_strength);
void crossover(Individual *parent1, Individual *parent2, Individual *child);


#endif