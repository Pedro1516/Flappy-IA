#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "neural.h"

bool initNeuron(Neuron *n, unsigned int weights_count, ACTIVATION activation)
{
    n->weights = malloc(weights_count * sizeof(float));

    if (n->weights == NULL)
        return false;

    n->weights_count = weights_count;
    n->activation = activation;
    n->output = 0.0f;

    n->bias = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;

    for (unsigned int i = 0; i < weights_count; i++)
    {
        n->weights[i] =
            ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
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

Population *createPopulation(unsigned int individuals_count, unsigned int inputs_count, unsigned int layers_count, unsigned int *neurons_per_layer, ACTIVATION *activations, float mutation_rate, float mutation_strength)
{
}

void freeNeuron(Neuron *neuron)
{
    if (neuron == NULL)
        return;

    free(neuron->weights);
    neuron->weights = NULL;
}

void freeLayer(Layer *layer)
{
    if (layer == NULL)
        return;

    for (unsigned int i = 0; i < layer->neurons_count; i++)
        freeNeuron(&layer->neurons[i]);

    free(layer->neurons);
    layer->neurons = NULL;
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

void freePopulation(Population *population)
{
}

static float sigmoid(float x)
{
    return 1 / (1 + expf(-x);)
}

static float relu(float x)
{
    return x > 0 ? x : 0;
}

static float leak_relu(float x, float gradient)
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
        return leak_relu(x, 0.01f);
    case TANH:
        return tanh_activation(x);
    case LINEAR:
        return x;
    default:
        return x;
    }
}