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

    if (strlen(url) == 0)
        return NULL;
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
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64)");
    res = curl_easy_perform(curl);

    if (res != CURLE_OK)
        fprintf(stderr, "curl_easy_performource) failed: %s\nURL == %s\n", curl_easy_strerror(res), url);
    printf("_________________________________\n\n");
    // Nettoyage
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return html.data;
}

char            *getName(char *url, int len)
{
    while (len > 0)
    {
        if (url[len] == '/')
            return (url + len + 1);
        len--;
    }
    return (url);
}

size_t          writePict(void *ptr, size_t size, size_t nmemb, FILE *fd) {
    return fwrite(ptr, size, nmemb, fd); }

void            urlPictDL(char *src, int len, char *path)
{
    CURL        *curl;
    CURLcode    res;
    FILE        *fd;
    char        *name;
    char        *url = malloc((sizeof(char)) * (len + 1));
    char        *fullPath = malloc((sizeof(char)) * (len + strlen(path) + 1));
    
    if (!url || !fullPath)
        return;
    strncpy(url, src, len);
    url[len]='\0';
    name = getName(url, len);
    curl = curl_easy_init();
    if (!curl || strlen(src) == 0)
        return;
    sprintf(fullPath, "%s%s", path, name);
    fd = fopen(fullPath, "wb");
    if (!fd)
        return;

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writePict);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fd);
    res = curl_easy_perform(curl);
    if (res != CURLE_OK)
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));

    curl_easy_cleanup(curl);
    curl_global_cleanup();
    fclose(fd);
    free(url);
    free(fullPath);
}

void            pictDownloader(char *url, char *path)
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
    int end = 0;
    int len;
    regmatch_t  pmatch[preg.re_nsub];

    while ((regexec(&preg, htmlSourceCode += end, preg.re_nsub, pmatch, 0) == 0))
    {
        start = pmatch[1].rm_so;
        end   = pmatch[1].rm_eo;
        len   = end - start;
        urlPictDL(htmlSourceCode + start, len, path);
    }
    regfree(&preg);
}

void            linkFinder(char *url, char *path, int lvl)
{
    char        errorMsg[256];
    char        *htmlSourceCode;
    const char  *linkRegex;
    regex_t     preg;
    int         err;
    linkRegex = "\"(https?://[^\"]+)\"";
    printf("LE LVL EST DE %d\n", lvl);
    htmlSourceCode = htmlSourceCodeGetter(url);
    if (htmlSourceCode == NULL) {
        return;
    }
    err = regcomp(&preg, linkRegex, REG_EXTENDED);
    if (err)
    {
        regerror(err, &preg, errorMsg, sizeof(errorMsg));
        fprintf(stderr, "Erreur regcomp() (%d) : %s\n", err, errorMsg);
        return; 
    }
    int start;
    int end = 0;
    int len;
    regmatch_t  pmatch[2];

    while ((regexec(&preg, htmlSourceCode += end, 2, pmatch, 0) == 0))
    {
        start = pmatch[1].rm_so;
        end   = pmatch[1].rm_eo;
        len   = end - start;
     
        char *match = malloc((sizeof(char)) * (len + 1));
        if (!match)
            break;
        
        strncpy(match, htmlSourceCode + start, len);
        match[len] = '\0';
        if (strstr(match, ".jpg") == NULL && 
            strstr(match, ".jpeg") == NULL && 
            strstr(match, ".png") == NULL && 
            strstr(match, ".gif") == NULL && 
            strstr(match, ".bmp") == NULL && 
            strstr(match, ".webp") == NULL && 
            strstr(match, ".svg") == NULL &&
            lvl >= 0 && strlen(match) > 0) {
                printf("URL PARENT : %s\n", url);
                linkFinder(match, path, lvl - 1);
                pictDownloader(match, path);
        }
        free(match);
    }
    regfree(&preg);
}

int             main(int argc, char **argv)
{
    int         lvl;
    char        *url;
    char        *path = "/Users/administrateur/42/PiscineCyber/Arachnida/blop/";
    //check arguments
    //...

    lvl = 2;
    url = argv[1];
 
    //pictDownloader(url, path);
    linkFinder(url, path, lvl);
    return 0;
}
