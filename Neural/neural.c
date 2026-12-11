#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "neural.h"

static float sigmoid(float x);
static float relu(float x);
static float tanh_activation(float x);
static float leaky_relu(float x, float gradient);

static float randomFloat(float min, float max)
{
    return min + ((float)rand() / RAND_MAX) * (max - min);
}

bool initNeuron(Neuron *n, unsigned int weights_count, ACTIVATION activation)
{
    n->weights = malloc(weights_count * sizeof(float));

    if (n->weights == NULL)
        return false;

    n->weights_count = weights_count;
    n->activation = activation;
    n->output = 0.0f;

    n->bias = randomFloat(-1.0f, 1.0f);

    for (unsigned int i = 0; i < weights_count; i++)
    {
        n->weights[i] = randomFloat(-1.0f, 1.0f);
    }

    return true;
}

bool initLayer(Layer *l, unsigned int neurons_count, unsigned int inputs_count, ACTIVATION activation)
{
    l->neurons_count = neurons_count;
    l->neurons = malloc(neurons_count * sizeof(Neuron));

    if (l->neurons == NULL)
        return false;

    for (unsigned int i = 0; i < neurons_count; i++)
    {
        if (!initNeuron(&l->neurons[i], inputs_count, activation))
        {
            for (unsigned int j = 0; j < i; j++)
                freeNeuron(&l->neurons[j]);

            free(l->neurons);
            l->neurons = NULL;
            return false;
        }
    }

    return true;
}

Network *createNetwork(unsigned int inputs_count, unsigned int layers_count, unsigned int *neurons_per_layer, ACTIVATION *activations)
{
    Network *n = malloc(sizeof(Network));

    if (n == NULL)
        return NULL;

    n->inputs_count = inputs_count;
    n->layers_count = layers_count;

    n->layers = malloc(layers_count * sizeof(Layer));

    if (n->layers == NULL)
    {
        free(n);
        return NULL;
    }

    for (unsigned int i = 0; i < layers_count; i++)
    {
        unsigned int inputs = (i == 0) ? inputs_count : neurons_per_layer[i - 1];

        if (!initLayer(&n->layers[i], neurons_per_layer[i], inputs, activations[i]))
        {
            for (unsigned int j = 0; j < i; j++)
                freeLayer(&n->layers[j]);

            free(n->layers);
            free(n);
            return NULL;
        }
    }

    return n;
}

bool initIndividual(Individual *ind, unsigned int inputs_count, unsigned int layers_count, unsigned int *neurons_per_layer, ACTIVATION *activations)
{
    ind->network = createNetwork(inputs_count, layers_count, neurons_per_layer, activations);
    if (ind->network == NULL)
        return false;

    ind->fitness = 0.0f;
    return true;
}

Population *createPopulation(unsigned int individuals_count, unsigned int inputs_count, unsigned int layers_count, unsigned int *neurons_per_layer, ACTIVATION *activations, float mutation_rate, float mutation_strength)
{
    Population *pop = malloc(sizeof(Population));
    if (pop == NULL)
        return NULL;

    pop->individuals = malloc(sizeof(Individual) * individuals_count);
    if (pop->individuals == NULL)
    {
        free(pop);
        return NULL;
    }

    pop->generation = 0;
    pop->individuals_count = individuals_count;
    pop->mutation_rate = mutation_rate;
    pop->mutation_strength = mutation_strength;

    for (size_t i = 0; i < individuals_count; i++)
    {
        if (!initIndividual(&pop->individuals[i], inputs_count, layers_count, neurons_per_layer, activations))
        {
            for (size_t j = 0; j < i; j++)
                freeIndividual(&pop->individuals[j]);

            free(pop->individuals);
            free(pop);

            return NULL;
        }
    }

    return pop;
}

void freeNeuron(Neuron *neuron)
{
    if (neuron == NULL)
        return;

    free(neuron->weights);

    neuron->weights = NULL;
    neuron->weights_count = 0;
    neuron->output = 0.0f;
}

void freeLayer(Layer *layer)
{
    if (layer == NULL)
        return;

    if (layer->neurons != NULL)
    {
        for (unsigned int i = 0; i < layer->neurons_count; i++)
            freeNeuron(&layer->neurons[i]);

        free(layer->neurons);
    }

    layer->neurons = NULL;
    layer->neurons_count = 0;
}

void freeNetwork(Network *network)
{
    if (network == NULL)
        return;

    for (unsigned int i = 0; i < network->layers_count; i++)
        freeLayer(&network->layers[i]);

    free(network->layers);
    free(network);
}

void freeIndividual(Individual *individual)
{
    if (individual == NULL)
        return;

    freeNetwork(individual->network);

    individual->network = NULL;
    individual->fitness = 0.0f;
}

void freePopulation(Population *population)
{
    if (population == NULL)
        return;

    for (size_t i = 0; i < population->individuals_count; i++)
        freeIndividual(&population->individuals[i]);

    free(population->individuals);
    free(population);
}

static float sigmoid(float x)
{
    return 1.0f / (1.0f + expf(-x));
}

static float relu(float x)
{
    return x > 0 ? x : 0;
}

static float leaky_relu(float x, float gradient)
{
    return x > 0 ? x : x * gradient;
}

static float tanh_activation(float x)
{
    return tanhf(x);
}

float activate(ACTIVATION activation, float x)
{
    switch (activation)
    {
    case SIGMOID:
        return sigmoid(x);
    case RELU:
        return relu(x);
    case LEAKY_RELU:
        return leaky_relu(x, 0.01f);
    case TANH:
        return tanh_activation(x);
    case LINEAR:
        return x;
    default:
        return x;
    }
}

void forwardNeuron(Neuron *neuron, float *inputs)
{
    neuron->output = neuron->bias;

    for (size_t i = 0; i < neuron->weights_count; i++)
        neuron->output += neuron->weights[i] * inputs[i];

    neuron->output = activate(neuron->activation, neuron->output);
}

void forwardLayer(Layer *layer, float *inputs)
{
    for (size_t i = 0; i < layer->neurons_count; i++)
        forwardNeuron(&layer->neurons[i], inputs);
}

void forwardNetwork(Network *network, float *inputs)
{
    for (size_t i = 0; i < network->layers_count; i++)
    {
        if (i == 0)
            forwardLayer(&network->layers[i], inputs);
        else
        {
            float outputs[network->layers[i - 1].neurons_count];
            for (size_t j = 0; j < network->layers[i - 1].neurons_count; j++)
                outputs[j] = network->layers[i - 1].neurons[j].output;

            forwardLayer(&network->layers[i], outputs);
        }
    }
}

void applyMutation(Individual *individual, float mutation_rate, float mutation_strength)
{
    Network *n = individual->network;
    float prob;

    for (size_t i = 0; i < n->layers_count; i++)
    {
        Layer *l = &n->layers[i];
        for (size_t j = 0; j < l->neurons_count; j++)
        {
            Neuron *neuron = &l->neurons[j];
            for (size_t w = 0; w < neuron->weights_count; w++)
            {
                prob = randomFloat(0.0f, 1.0f);

                if (prob >= mutation_rate)
                {
                    float mutation_value = randomFloat(-mutation_strength, mutation_strength);
                    neuron->weights[w] += mutation_value;
                }
            }

            prob = randomFloat(0.0f, 1.0f);
            if (prob >= mutation_rate)
                neuron->bias += randomFloat(-mutation_strength, mutation_strength);
        }
    }
}