#include <stdio.h>
#include <regex.h>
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
        // printf("code source : \n%s", html.data);
        printf("code source ok\n");
    } else {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }

    // Nettoyage
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return html.data;
}

void            pictDownloader(char *url)
{
    char        errorMsg[256];
    char        *htmlSourceCode;
    const char  *pictRegex;
    regex_t     preg;
    int         err;

    pictRegex = "(https?://[^\"\' \t\n\r>]+\\.(jpg|jpeg|png|gif|bmp)|data:image/[^\"\' \t\n\r>]+)";
    htmlSourceCode = htmlSourceCodeGetter(url);
    if (htmlSourceCode == NULL) {
        return;
    }
    err = regcomp(&preg, pictRegex, REG_EXTENDED);
    if (err)
    {
        regerror(err, &preg, errorMsg, sizeof(errorMsg));
        fprintf(stderr, "Erreur regcomp() (%d) : %s\n", err, errorMsg);
        return; 
    }
    int start;
    int end;
    int len;
    regmatch_t  pmatch[preg.re_nsub];

    while ((regexec(&preg, htmlSourceCode, preg.re_nsub, pmatch, 0) == 0))
    {
        start = pmatch[1].rm_so;
        end   = pmatch[1].rm_eo;
        len   = end - start;
     
        char *match = malloc((sizeof(char)) * (len + 1));
        if (!match)
            break;
        
        strncpy(match, htmlSourceCode + start, len);
        match[len] = '\0';
        printf("%s\n", match);
        free(match);
        htmlSourceCode += end;
    }
    regfree(&preg);
}

int             main(int argc, char **argv)
{
    char        *url;

    //check arguments
    //...

    url = argv[1];
 
    pictDownloader(url);
    return 0;
}
