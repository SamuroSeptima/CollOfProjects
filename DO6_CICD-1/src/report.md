# Basic CI/CD  
##  Part 1. Настройка gitlab-runner  
- Поднимем виртальную машину Ubuntu Server 22.04 LTS  
![alt text](images/image.png)  
- Скачаем и установим на виртуальную машину gitlab-runner  
    - Для установки gitlab-runner на Ubuntu сначала необходимо добавить оффициальный репозиторий GitLab  
    `curl -L "https://packages.gitlab.com/install/repositories/runner/gitlab-runner/script.deb.sh" | sudo bash`  
    ![alt text](images/image-1.png)  
    - `sudo apt-get install gitlab-runner`  
    ![alt text](images/image-2.png)  
- Запустим gitlab-runner для его для использования в текущем проекте (DO6_CICD).  
    - Для выполнения регистрации gitlab-runner для использования в текущем проекте необходимо выполнить команду:  
    `sudo gitlab-runner register`  
    - Данные для GitLab URL и registration token необходимо взять со страницы проекта.
    ![alt text](images/image-3.png)  
## Part 2. Сборка  
- Напишем этап для CI по сборке приложения из проекта C3_SimpleBashUtils  
    - Первым делом нужно склонировать оба проекта и перенести файлы из проекта C3_SimpleBashUtils в папку src текущего проекта  
    ![alt text](images/image-4.png)  
    ![alt text](images/image-5.png)  
    ![alt text](images/image-6.png)  
    - В корневой папке текущего проекта нужно создать файл .gitlab-ci.yml, и прописываем следующее:  
        ``` YML
        stages:
          - build

        build-stage:
          stage: build
          tags:
            - build
          script:
            - cd ./src/cat
            - make s21_cat
            - cd ../grep
            - make s21_grep
          artifacts:
            paths:
              - ./src/cat/s21_cat
              - ./src/grep/s21_grep
            expire_in: 30 days
         ```  
    - После пуша проекта на GitLab проверим выполнение пайплайна и этапа сборки проекта  
    ![alt text](images/image-7.png)  
## Part 3. Тест кодстайла  
- Напишем этап для CI, который запускает скрипт кодстайла (clang-format)  
    - Необходимо добавить проверку на стиль кода для проекта C3_SimpleBashUtils. Только теперь этап сборки будет style и в script будет прописана необходимая проверка на соответствие стилю (необходимо добавить флаг --Werror, чтобы работа завершалась в случае ошибки, а не продолжалась дальше).
        ``` YML
        stages:
            - build
            - style

        build-stage:
        stage: build
        tags:
            - build
        script:
            - cd ./src/cat
            - make s21_cat
            - cd ../grep
            - make s21_grep
        artifacts:
            paths:
            - ./src/cat/s21_cat
            - ./src/grep/s21_grep
            expire_in: 30 days

        style-stage:
        stage: style
        tags: 
            - style
        script:
            - cd ./src/
            - clang-format --Werror -n ./cat/*.c ./cat/*.h ./grep/*.c ./grep/*.h
        ```  
    - Cпециально допустим ошибку в код-стайле для того, чтобы проверить работоспособность на обнаружение ошибок и запушить проект  
    ![alt text](images/image-8.png)  
    - Исправим ошибки в код-стайле и проверить, что pipeline завершится до конца, не обнаружив никаких ошибок  
    ![alt text](images/image-9.png)  
## Part 4. Интеграционные тесты  
- Напишем этап для CI, который запускает твои интеграционные тесты из того же проекта  
    - Напишем скрипт, который будет запускать тесты. В случае их нахождения выводить на экран сколько тестов не прошли проверку    
        ``` bash
        #!/bin/bash

        set -e
        chmod +x ../cat/test_cat_func.sh ../grep/test_grep_func.sh

        # CAT tests
        cd ../cat
        ./tests.sh > test_cat_func_result.txt 2>&1

        if grep -q "FAILED: 0" ./test_cat_func_result.txt; then
        echo "Tests for cat passed"
        else
        echo "Tests for cat failed"
        grep "FAILED" ./test_cat_func_result.txt
        exit 1
        fi

        # GREP tests
        cd ../grep
        ./test_func_grep.sh > test_grep_func_result.txt 2>&1

        if grep -q "FAIL: 0" ./test_grep_func_result.txt; then
        echo "Tests for grep passed"
        else
        echo "Tests for grep failed"
        grep "FAIL:" ./test_grep_func_result.txt 
        exit 1
        fi
        ```
    - Теперь необходимо интегрировать запуск этого скрипта в файл `gitlab-ci.yml`:  
        ``` YML
        stages:
            - build
            - style
            - test

        build-stage:
            stage: build
            tags:
                - build
            script:
                - cd ./src/cat
                - make s21_cat
                - cd ../grep
                - make s21_grep
            artifacts:
                paths:
                - ./src/cat/s21_cat
                - ./src/grep/s21_grep
                expire_in: 30 days

        style-stage:
            stage: style
            tags: 
                - style
            script:
                - cd ./src/
                - clang-format --Werror -n ./cat/*.c ./cat/*.h ./grep/*.c ./grep/*.h

        test-stage:
            stage: test
            needs: ["build-stage", "style-stage"]
            tags:
                - test
            script:
                - cd ./src/scripts
                - chmod +x integration_tests.sh
                - ./integration_tests.sh
        ```
    - Cпециально допуститим ошибку в тестах cat, чтобы проверить работоспособность проверки при запуске pipeline  
    ![alt text](images/image-10.png)  
    - Исправим ошибку  
    ![alt text](images/image-11.png)  
## Part 5. Этап деплоя  
- Поднимем вторую виртуальную машину  
![alt text](images/image-12.png)  
- Сгенерируем ssh ключи на обоих машинах  
![alt text](images/image-13.png)  
- Обменяемся ключами  
![alt text](images/image-14.png)  
- Настроим права на второй машине  
![alt text](images/image-18.png)  
- Напишем этап для CD, который «разворачивает» проект на другой виртуальной машине  
![alt text](images/image-17.png)
- Напишем bash-скрипт, который при помощи ssh и scp копирует файлы, полученные после сборки (артефакты), в директорию /usr/local/bin второй виртуальной машины  
![alt text](images/image30.png)
- Запушим проект и запустим последний этап  
![alt text](images/image-19.png)  
![alt text](images/image-20.png)  
- Проверим файлы на второй машине  
![alt text](images/image-21.png)  
## THE END  