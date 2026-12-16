
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

typedef enum
{
    NS_GREEN,
    NS_YELLOW,
    ALL_RED_TO_EW,
    EW_GREEN,
    EW_YELLOW,
    ALL_RED_TO_NS,
    PED_CROSSING
} TrafficState;

TrafficState currentState = NS_GREEN;
int pedestrianRequest = 0;

void setColor(int color)
{
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
#else
    printf("\033[%dm", color);
#endif
}

void resetColor()
{
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#else
    printf("\033[0m");
#endif
}

void showLight(const char *name, TrafficState state,
               TrafficState green, TrafficState yellow)
{
    printf("%s : ", name);

    if (state == green)
    {
        setColor(10);
        printf("● GREEN");
    }
    else if (state == yellow)
    {
        setColor(14);
        printf("● YELLOW");
    }
    else
    {
        setColor(12);
        printf("● RED");
    }

    resetColor();
    printf("\n");
}

void displaySignal()
{
    printf("\n====================================\n");
    printf("       SMART TRAFFIC CONTROL\n");
    printf("====================================\n");

    showLight("North-South Road", currentState,
              NS_GREEN, NS_YELLOW);

    showLight("East-West Road", currentState,
              EW_GREEN, EW_YELLOW);

    if (currentState == PED_CROSSING)
    {
        setColor(10);
        printf("Pedestrian Signal : WALK\n");
        resetColor();
    }
    else
    {
        setColor(12);
        printf("Pedestrian Signal : STOP\n");
        resetColor();
    }

    printf("------------------------------------\n");

    if (pedestrianRequest)
        printf("Pedestrian Request : PENDING\n");
    else
        printf("Pedestrian Request : NONE\n");

    printf("====================================\n");
}

void nextState()
{
    switch (currentState)
    {
        case NS_GREEN:
            currentState = NS_YELLOW;
            break;

        case NS_YELLOW:
            currentState = ALL_RED_TO_EW;
            break;

        case ALL_RED_TO_EW:
            currentState = EW_GREEN;
            break;

        case EW_GREEN:
            currentState = EW_YELLOW;
            break;

        case EW_YELLOW:
            currentState = ALL_RED_TO_NS;
            break;

        case ALL_RED_TO_NS:
            if (pedestrianRequest)
            {
                currentState = PED_CROSSING;
                pedestrianRequest = 0;
            }
            else
                currentState = NS_GREEN;
            break;

        case PED_CROSSING:
            currentState = NS_GREEN;
            break;
    }
}

int main()
{
    char choice[20];

    printf("\nSMART TRAFFIC LIGHT SIMULATION\n");

    while (1)
    {
        displaySignal();

        printf("\nN - Next State");
        printf("\nP - Pedestrian Request");
        printf("\nQ - Quit");

        printf("\n\nEnter your choice: ");

        if (fgets(choice, sizeof(choice), stdin) == NULL)
            break;

        if (choice[0] == 'N' || choice[0] == 'n')
        {
            nextState();
        }
        else if (choice[0] == 'P' || choice[0] == 'p')
        {
            if (currentState == PED_CROSSING ||
                pedestrianRequest)
                printf("\nRequest already active!\n");
            else
            {
                pedestrianRequest = 1;
                printf("\nPedestrian request registered!\n");
            }
        }
        else if (choice[0] == 'Q' || choice[0] == 'q')
        {
            printf("\nSimulation stopped. Thank you!\n");
            break;
        }
        else
        {
            printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
