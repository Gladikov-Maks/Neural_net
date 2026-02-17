#include <iostream>
#include <vector>
#include <cmath>

using namespace std;


double Neura(double x)
{
    return 1.0 / (1.0 + exp(-x));
}

class NeuralNetwork {
private:
    vector<vector<double>> input_to_hidden_weights;
    vector<vector<double>> hidden_to_output_weights;
    vector<double> hidden_layer;
    vector<double> output_layer;

public:
    NeuralNetwork() {
        // Инициализация весов между входным и скрытым нейронами
        input_to_hidden_weights = vector<vector<double>>(3, vector<double>(3));
        hidden_to_output_weights = vector<vector<double>>(3, vector<double>(2));
        hidden_layer = vector<double>(3);
        output_layer = vector<double>(2);


        // Заполнение весов от входных нейронов
        input_to_hidden_weights[0][0] = 0.45;
        input_to_hidden_weights[0][1] = 0.72;
        input_to_hidden_weights[0][2] = 0.3;

        input_to_hidden_weights[1][0] = -0.12;
        input_to_hidden_weights[1][1] = 0.13;
        input_to_hidden_weights[1][2] = -0.1;


        input_to_hidden_weights[2][0] = 0.18;
        input_to_hidden_weights[2][1] = -0.56;
        input_to_hidden_weights[2][2] = 0.8;


        // Заполнение весов от скрытых нейронов
        hidden_to_output_weights[0][0] = 0.15;
        hidden_to_output_weights[0][1] = 0.2;

        hidden_to_output_weights[1][0] = -2.3;
        hidden_to_output_weights[1][1] = -1.7;

        hidden_to_output_weights[2][0] = 0.66;
        hidden_to_output_weights[2][1] = 0.21;
    }

    vector<double> feedforward(vector<double> &inputs) {
        // Проходим через скрытый слой
        for (int i = 0; i < 3; i++) {
            hidden_layer[i] = 0;
            for (int j = 0; j < 3; j++) {
                hidden_layer[i] += inputs[j] * input_to_hidden_weights[j][i];
            }
            hidden_layer[i] = Neura(hidden_layer[i]);
        }

        // Проходим через выходной слой
        for (int i = 0; i < 2; i++) {
            output_layer[i] = 0;
            for (int j = 0; j < 3; j++) {
                output_layer[i] += hidden_layer[j] * hidden_to_output_weights[j][i];
            }
            output_layer[i] = Neura(output_layer[i]);
        }

        return output_layer;
    }
};

int main()
{
    NeuralNetwork nn;

    // Пример данных для обучения (XOR)
    vector<vector<double>> training_inputs = {
            {1, 1.5, 2}
    };


    // Тестирование нейросети
    for (const auto& input : training_inputs)
    {
        vector<double> output = nn.feedforward(const_cast<vector<double>&>(input));
        cout << "Ввод: (" << input[0] << ", " << input[1] << ", " << input[2] << ") => Вывод: ("
             << output[0] << ", " << output[1] << ")" << endl;
    }

    return 0;
}