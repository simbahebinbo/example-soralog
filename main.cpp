#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <soralog/impl/configurator_from_yaml.hpp>
#include <soralog/macro.hpp>
#include <soralog/util.hpp>

#include "logging_object.hpp"

int main() {
  auto configurator = std::make_shared<soralog::ConfiguratorFromYAML>(
      std::filesystem::path("./logger.yml"));

  soralog::LoggingSystem log_system(configurator);

  auto r = log_system.configure();
  if (not r.message.empty()) {
    (r.has_error ? std::cerr : std::cout) << r.message << std::endl;
  }
  if (r.has_error) {
    return EXIT_FAILURE;
  }

  soralog::util::setThreadName("MainThread");

  auto main_log = log_system.getLogger("main", "main");

  main_log->info("Bad logging (one arg for two placeholders): {} {}", 1);
  main_log->info("Bad logging (unclosed placeholders): {", 1);

  main_log->info("Start");

  auto lambda = [](const auto &tag) {
    std::cout << "CALCULATED: " << tag << std::endl;
    return tag;
  };

  main_log->setLevel(soralog::Level::TRACE);
  main_log->debug("{}", lambda("logger: debug msg for trace level"));
  SL_DEBUG(main_log, "{}", lambda("macro: debug msg for trace level"));

  main_log->setLevel(soralog::Level::INFO);
  main_log->debug("{}", lambda("logger: debug msg for info level"));
  SL_DEBUG(main_log, "{}", lambda("macro: debug msg for info level"));

  std::string generated_format = "<{}>";
  main_log->debug(generated_format, "works!");

  std::vector<std::shared_ptr<std::thread>> threads;
  for (const auto &name :
       {"SecondThread", "ThirdThread", "FourthThread", "FifthThread"}) {
    threads.emplace_back(std::make_shared<std::thread>([&, name] {
      soralog::util::setThreadName(name);
      LoggingObject object(log_system);
      object.method();
    }));
  }

  main_log->info(
      "Very long message  |.....30->|.....40->|.....50->|.....60->|.....70->|"
      ".....80->|.....90->|....100->|....110->|....120->|....130->|....140->|");

  auto dynamic_format = std::string("Custom made format: {} ==>") + "<== {}";
  main_log->info(dynamic_format, 1, 2);
  SL_INFO(main_log, dynamic_format, 3, 4);

  LoggingObject object(log_system);
  object.method();

  for (auto &thread : threads) {
    thread->join();
  }

  main_log->info("Finish");

  return 0;
}
