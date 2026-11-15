#include <SDL3/SDL_main.h> // only include this one in the source file with main()!

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/factories/component_factory.hpp>
#include <HotBeanEngine/factories/system_factory.hpp>

/**
 * The main function of the program.
 *
 * @param argc the number of command line arguments
 * @param args an array of command line arguments
 *
 * @return an integer indicating the exit status of the program
 */
int main(int argc, char *argv[]) {
    HBE::Application::Application app = HBE::Application::Application(
        std::make_unique<HBE::Factories::ComponentFactory>(), std::make_unique<HBE::Factories::SystemFactory>());
    app.Start();

    return 0;
}