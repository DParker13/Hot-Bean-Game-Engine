#include <SDL3/SDL_main.h> // only include this one in the source file with main()!

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/factories/component_factory.hpp>
#include <AnalemmaEngine/factories/system_factory.hpp>

/**
 * The main function of the program.
 *
 * @param argc the number of command line arguments
 * @param args an array of command line arguments
 *
 * @return an integer indicating the exit status of the program
 */
int main(int argc, char *argv[]) {
    AE::Application::Application app = AE::Application::Application(
        std::make_unique<AE::Factories::ComponentFactory>(), std::make_unique<AE::Factories::SystemFactory>());
    app.Start();

    return 0;
}