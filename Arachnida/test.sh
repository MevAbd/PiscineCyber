#!/bin/bash
set -x
checkedUrl=()


dlPic()
{
    url=$1
    path=$2
    urlPictList=()
    urlCurlResult=$(curl man curl $url)
    pictNameRegex='[^/]+?(.(jpeg|jpg|png|gif|bmp){1})'
    urlRegex='(https|http)://[^"]+?(.(jpeg|jpg|png|gif|bmp){1})'

    while IFS= read -r line; do
        urlPictList+=("$line")
    done < <(echo "$urlCurlResult" | grep -Eo "$urlRegex")

    for urlPict in "${urlPictList[@]}"; do
        pictName=$(echo "$urlPict" | grep -Eo "$pictNameRegex")
        pictPath="${path}${pictName}"
        curl -o "$pictPath" "$urlPict"
    done
}

checkLine()
{
    url=$1
    for elem in "${checkedUrl[@]}"; do
        if [ "$elem" = "$url" ]; then
            return 1
        fi
    done

    return 0
}

linkFinder()
{
    url=$1
    path='/Users/administrateur/42/secu/bla/'

    urlList=$(curl "$url" | grep -Eo '(http|https)://[^"]+' | grep -viE '.(jpg|jpeg|png|gif|webp|svg|bmp)')

    while IFS= read -r line; do
        checkLine "$line"
        if [ $? -eq 0 ]; then
            #dlPic "$line" "$path"
            checkedUrl+=("$line")
        fi
    done < <(echo "$urlList")

    return "$urlList"
}

main()
{
    url=$1
    urlSourceCode=$(curl -s "$url")
    echo "$urlSourceCode"

    # testString= linkFinder "$1" "blabla"
    # echo "$testString%i"
}

main $1