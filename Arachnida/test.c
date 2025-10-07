#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <curl/curl.h>

struct MemoryStruct {
    char        *data;
    size_t      size;
};

// Callback qui sera appelée par libcurl quand il reçoit des données
static size_t   WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t      totalSize;
    struct      MemoryStruct *mem;

    totalSize = size * nmemb;
    mem = (struct MemoryStruct *)userp;

    char *ptr = realloc(mem->data, mem->size + totalSize + 1);
    if (ptr == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        return 0;
    }

    mem->data = ptr;
    memcpy(
        &(mem->data[mem->size]),
        contents,
        totalSize
    );
    mem->size += totalSize;
    mem->data[mem->size] = 0;

    return totalSize;
}

char*           htmlSourceCodeGetter(char *url)
{
    CURL        *curl;
    CURLcode    res;
    struct      MemoryStruct html;

    html.data = malloc(1);
    html.size = 0;

    // Initialisation de libcurl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(!curl) {
        return NULL;
    }
        
    // Définir l'URL à appeler
    curl_easy_setopt(curl, CURLOPT_URL, url);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&html);
    curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, "");
    res = curl_easy_perform(curl);

    if(res == CURLE_OK) {
        printf("code source : \n%s", html.data);
    } else {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }

    // Nettoyage
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return html.data;
}

int             main(int argc, char **argv)
{
    char        *url;
    char        *htmlSourceCode;

    //check arguments
    //...

    url = argv[1];

    htmlSourceCode = htmlSourceCodeGetter(url);
    
    if (htmlSourceCode == NULL) {
        return 1;
    }

    return 0;
}