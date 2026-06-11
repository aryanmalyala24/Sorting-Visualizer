#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <memory>
#include <stack>

// ==================== Constants ====================
const int SCREEN_WIDTH = 1200;
const int SCREEN_HEIGHT = 600;
const int NUM_BARS = 150;
const int MAX_HEIGHT = SCREEN_HEIGHT - 50;
const int BAR_WIDTH = SCREEN_WIDTH / NUM_BARS;
const int BAR_OFFSET = 30;

const Uint32 COLOR_BLACK = 0xFF000000;
const Uint32 COLOR_WHITE = 0xFFFFFFFF;
const Uint32 COLOR_RED = 0xFF0000FF;
const Uint32 COLOR_GREEN = 0xFF00FF00;
const Uint32 COLOR_BLUE = 0xFFFF0000;

// ==================== Base SortingAlgorithm ====================
class SortingAlgorithm
{
protected:
    std::vector<int> &arr;
    bool done;
    int compareIdx1, compareIdx2;
    int pivotIdx;

public:
    SortingAlgorithm(std::vector<int> &array) : arr(array), done(false), compareIdx1(-1), compareIdx2(-1), pivotIdx(-1) {}
    virtual ~SortingAlgorithm() = default;
    virtual void step() = 0;
    bool isDone() const { return done; }
    int getCompareIdx1() const { return compareIdx1; }
    int getCompareIdx2() const { return compareIdx2; }
    int getPivotIdx() const { return pivotIdx; }
    void resetComparison() { compareIdx1 = compareIdx2 = pivotIdx = -1; }
    virtual void resetState() = 0;
};

// ==================== Bubble Sort ====================
class BubbleSort : public SortingAlgorithm
{
private:
    int i, j, n;

public:
    BubbleSort(std::vector<int> &array) : SortingAlgorithm(array), i(0), j(0), n(arr.size()) {}
    void resetState() override
    {
        i = 0;
        j = 0;
        done = false;
        n = arr.size();
        resetComparison();
    }
    void step() override
    {
        if (done)
            return;
        if (i < n - 1)
        {
            if (j < n - i - 1)
            {
                compareIdx1 = j;
                compareIdx2 = j + 1;
                if (arr[j] > arr[j + 1])
                    std::swap(arr[j], arr[j + 1]);
                j++;
            }
            else
            {
                j = 0;
                i++;
                compareIdx1 = compareIdx2 = -1;
            }
        }
        else
        {
            done = true;
            compareIdx1 = compareIdx2 = -1;
        }
    }
};

// ==================== Selection Sort ====================
class SelectionSort : public SortingAlgorithm
{
private:
    int i, j, minIdx, n;

public:
    SelectionSort(std::vector<int> &array) : SortingAlgorithm(array), i(0), j(1), minIdx(0), n(arr.size()) {}
    void resetState() override
    {
        i = 0;
        j = 1;
        minIdx = 0;
        done = false;
        n = arr.size();
        resetComparison();
    }
    void step() override
    {
        if (done)
            return;
        if (i < n - 1)
        {
            if (j < n)
            {
                compareIdx1 = j;
                compareIdx2 = minIdx;
                if (arr[j] < arr[minIdx])
                    minIdx = j;
                j++;
            }
            else
            {
                if (minIdx != i)
                    std::swap(arr[i], arr[minIdx]);
                i++;
                j = i + 1;
                minIdx = i;
                compareIdx1 = compareIdx2 = -1;
            }
        }
        else
        {
            done = true;
            compareIdx1 = compareIdx2 = -1;
        }
    }
};

// ==================== Insertion Sort ====================
class InsertionSort : public SortingAlgorithm
{
private:
    int i, j, key, n;
    bool shifting;

public:
    InsertionSort(std::vector<int> &array) : SortingAlgorithm(array), i(1), j(0), key(0), n(arr.size()), shifting(false) {}
    void resetState() override
    {
        i = 1;
        j = 0;
        key = 0;
        shifting = false;
        done = false;
        n = arr.size();
        resetComparison();
    }
    void step() override
    {
        if (done)
            return;
        if (i < n)
        {
            if (!shifting)
            {
                key = arr[i];
                j = i - 1;
                shifting = true;
            }
            if (j >= 0 && arr[j] > key)
            {
                compareIdx1 = j;
                compareIdx2 = j + 1;
                arr[j + 1] = arr[j];
                j--;
            }
            else
            {
                arr[j + 1] = key;
                i++;
                shifting = false;
                compareIdx1 = compareIdx2 = -1;
            }
        }
        else
        {
            done = true;
            compareIdx1 = compareIdx2 = -1;
        }
    }
};

// ==================== Merge Sort (Incremental) ====================
class MergeSort : public SortingAlgorithm
{
private:
    std::vector<int> temp;
    int width, left;
    bool merging, copyingBack;
    int mergeLow, mergeMid, mergeHigh, leftPos, rightPos, tempPos, copyPos;

public:
    MergeSort(std::vector<int> &array) : SortingAlgorithm(array), temp(arr.size()), width(1), left(0), merging(false), copyingBack(false) {}
    void resetState() override
    {
        temp.assign(arr.size(), 0);
        width = 1;
        left = 0;
        merging = false;
        copyingBack = false;
        done = false;
        resetComparison();
    }
    void step() override
    {
        if (done)
            return;
        int n = arr.size();
        if (copyingBack)
        {
            if (copyPos < mergeHigh)
            {
                arr[copyPos] = temp[copyPos];
                copyPos++;
            }
            else
            {
                copyingBack = false;
                left += 2 * width;
            }
            return;
        }
        if (merging)
        {
            if (leftPos < mergeMid && (rightPos >= mergeHigh || arr[leftPos] <= arr[rightPos]))
            {
                compareIdx1 = leftPos;
                compareIdx2 = rightPos;
                temp[tempPos++] = arr[leftPos++];
            }
            else if (rightPos < mergeHigh)
            {
                compareIdx1 = leftPos;
                compareIdx2 = rightPos;
                temp[tempPos++] = arr[rightPos++];
            }
            else
            {
                merging = false;
                copyingBack = true;
                copyPos = mergeLow;
                compareIdx1 = compareIdx2 = -1;
            }
            return;
        }
        if (width < n)
        {
            if (left < n)
            {
                mergeLow = left;
                mergeMid = std::min(left + width, n);
                mergeHigh = std::min(left + 2 * width, n);
                leftPos = mergeLow;
                rightPos = mergeMid;
                tempPos = mergeLow;
                merging = true;
            }
            else
            {
                left = 0;
                width *= 2;
            }
        }
        else
        {
            done = true;
            compareIdx1 = compareIdx2 = -1;
        }
    }
};

// ==================== Quick Sort (Incremental) ====================
class QuickSort : public SortingAlgorithm
{
private:
    std::stack<std::pair<int, int>> stack;
    bool partitioning;
    int low, high, i, j, pivotValue;

public:
    QuickSort(std::vector<int> &array) : SortingAlgorithm(array), partitioning(false) {}
    void resetState() override
    {
        while (!stack.empty())
            stack.pop();
        if (!arr.empty())
            stack.push({0, (int)arr.size() - 1});
        partitioning = false;
        done = false;
        resetComparison();
    }
    void step() override
    {
        if (done)
            return;
        if (partitioning)
        {
            if (j < high)
            {
                compareIdx1 = j;
                compareIdx2 = high;
                pivotIdx = high;
                if (arr[j] <= pivotValue)
                {
                    std::swap(arr[i], arr[j]);
                    i++;
                }
                j++;
            }
            else
            {
                std::swap(arr[i], arr[high]);
                pivotIdx = i;
                if (i + 1 < high)
                    stack.push({i + 1, high});
                if (low < i - 1)
                    stack.push({low, i - 1});
                partitioning = false;
                compareIdx1 = compareIdx2 = -1;
                pivotIdx = -1;
            }
            return;
        }
        if (stack.empty())
        {
            done = true;
            compareIdx1 = compareIdx2 = -1;
            pivotIdx = -1;
            return;
        }
        auto [l, h] = stack.top();
        stack.pop();
        if (l < h)
        {
            low = l;
            high = h;
            pivotValue = arr[high];
            i = low;
            j = low;
            partitioning = true;
        }
    }
};

// ==================== Visualizer ====================
class Visualizer
{
private:
    SDL_Window *window;
    SDL_Renderer *renderer;
    std::vector<int> array;
    std::unique_ptr<SortingAlgorithm> algorithm;
    bool paused;
    int speedSteps;

    void generateRandomArray()
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(10, MAX_HEIGHT);
        array.resize(NUM_BARS);
        for (int i = 0; i < NUM_BARS; i++)
            array[i] = dist(gen);
        if (algorithm)
            algorithm->resetState();
    }

    void drawBar(int idx, int height, Uint32 color)
    {
        SDL_Rect rect = {idx * BAR_WIDTH, SCREEN_HEIGHT - height - BAR_OFFSET, BAR_WIDTH - 1, height};
        SDL_SetRenderDrawColor(renderer, (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, (color >> 24) & 0xFF);
        SDL_RenderFillRect(renderer, &rect);
    }

    void render()
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        bool allSorted = algorithm && algorithm->isDone();
        for (int i = 0; i < NUM_BARS; i++)
        {
            Uint32 color = COLOR_WHITE;
            if (allSorted)
                color = COLOR_GREEN;
            else if (algorithm)
            {
                if (i == algorithm->getPivotIdx())
                    color = COLOR_BLUE;
                else if (i == algorithm->getCompareIdx1() || i == algorithm->getCompareIdx2())
                    color = COLOR_RED;
            }
            drawBar(i, array[i], color);
        }
        std::string title = "Sorting Visualizer | ";
        if (algorithm)
        {
            if (typeid(*algorithm) == typeid(BubbleSort))
                title += "Bubble Sort";
            else if (typeid(*algorithm) == typeid(SelectionSort))
                title += "Selection Sort";
            else if (typeid(*algorithm) == typeid(InsertionSort))
                title += "Insertion Sort";
            else if (typeid(*algorithm) == typeid(MergeSort))
                title += "Merge Sort";
            else if (typeid(*algorithm) == typeid(QuickSort))
                title += "Quick Sort";
            else
                title += "None (press 1-5)";
        }
        else
            title += "None (press 1-5)";
        title += " | Speed: " + std::to_string(speedSteps) + " | " + (paused ? "PAUSED" : "RUNNING");
        SDL_SetWindowTitle(window, title.c_str());
        SDL_RenderPresent(renderer);
    }

public:
    Visualizer() : window(nullptr), renderer(nullptr), paused(true), speedSteps(2)
    {
        SDL_Init(SDL_INIT_VIDEO);
        window = SDL_CreateWindow("Sorting Visualizer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                  SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        generateRandomArray();
        algorithm = nullptr; // No algorithm selected initially
    }
    ~Visualizer()
    {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    template <typename T>
    void setAlgorithm()
    {
        algorithm = std::make_unique<T>(array);
        algorithm->resetState();
        paused = false; // Auto-start when algorithm selected
    }

    void handleEvent(const SDL_Event &event)
    {
        if (event.type == SDL_KEYDOWN)
        {
            switch (event.key.keysym.sym)
            {
            case SDLK_1:
                setAlgorithm<BubbleSort>();
                break;
            case SDLK_2:
                setAlgorithm<SelectionSort>();
                break;
            case SDLK_3:
                setAlgorithm<InsertionSort>();
                break;
            case SDLK_4:
                setAlgorithm<MergeSort>();
                break;
            case SDLK_5:
                setAlgorithm<QuickSort>();
                break;
            case SDLK_r:
                generateRandomArray();
                if (algorithm)
                    algorithm->resetState();
                paused = false;
                break;
            case SDLK_SPACE:
                paused = !paused;
                break;
            case SDLK_UP:
                speedSteps = std::min(20, speedSteps + 1);
                break;
            case SDLK_DOWN:
                speedSteps = std::max(1, speedSteps - 1);
                break;
            case SDLK_ESCAPE:
                exit(0);
                break;
            default:
                break;
            }
        }
    }

    void update()
    {
        if (algorithm)
            algorithm->resetComparison();
        if (!paused && algorithm && !algorithm->isDone())
        {
            for (int step = 0; step < speedSteps; step++)
            {
                algorithm->step();
                if (algorithm->isDone())
                    break;
            }
        }
        render();
    }
};

int main(int argc, char *argv[])
{
    Visualizer visualizer;
    SDL_Event event;
    bool running = true;
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
            visualizer.handleEvent(event);
        }
        visualizer.update();
        SDL_Delay(16);
    }
    return 0;
}