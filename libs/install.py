#!/usr/bin/python3

import os
import sys
import subprocess
import logging
from pathlib import Path
from dotenv import load_dotenv

LOGGER = logging.getLogger(__name__)

PACKAGE_MANAGERS = {
    "linuxmint": "apt",
    "ubuntu": "apt"
}

APT_LIBRARIES = ("libgtk-4-dev", "libadwaita-1-dev")

def deduce_linux_package_manager() -> str:
    OS_RELEASE = Path("/etc/os-release")
    package_manager_not_found_exception = Exception("Linux OS Package manager could't be deduced")
    
    if OS_RELEASE.is_file():
        load_dotenv(OS_RELEASE)
        id = os.getenv("ID")
        id_like = os.getenv("ID_LIKE")

        if (id is None or id_like is None):
            raise package_manager_not_found_exception

        id_like = id_like.split(" ")
        LOGGER.info(f"Linux OS: {id}. From distribution: {", ".join(id_like)}")

        checked_managers = set()
        for distribution in [id] + id_like:
            if distribution not in PACKAGE_MANAGERS:
                continue

            package_manager = PACKAGE_MANAGERS[distribution]
            if package_manager in checked_managers:
                continue

            
            response = input(f"Is {package_manager} your package manager?[Y/n]: ")
            if response.lower() == "y":
                return package_manager
            else:
                checked_managers.add(package_manager)

    raise package_manager_not_found_exception

def install_libs_with_package_manager(package_manager: str) -> None:
    match package_manager:
        case "apt":
            apt_update_command = "sudo apt update"
            apt_install_command = f"sudo apt install {" ".join(APT_LIBRARIES)}"

            LOGGER.info(f"Executing command: '{apt_update_command}'")
            subprocess.run(
                args=apt_update_command, 
                stdout=sys.stdout, 
                stderr=sys.stderr,
                shell=True
            )
            LOGGER.info(f"Executing command: '{apt_install_command}'")
            subprocess.run(
                args=apt_install_command, 
                stdout=sys.stdout, 
                stderr=sys.stderr,
                shell=True
            )
            

def main():
    logging.basicConfig(
        level=logging.INFO
    )
    platform = sys.platform
    if (platform == "linux"):
        LOGGER.info("Linux OS detected.")
        try:
            package_manager = deduce_linux_package_manager()
            install_libs_with_package_manager(package_manager)
        except Exception as critical_message:
            LOGGER.critical(critical_message)
            return 1
    else:
        LOGGER.critical("Platform not supported.")
        return 1

    logging.shutdown()
    

if __name__ == '__main__':
    main()