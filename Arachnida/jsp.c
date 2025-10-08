#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

int main()
{
    const char *htmlSrcCode = "</div><div class=\"elementor-carousel-image-overlay e-overlay-animation-fade\"> préparer sa maison avant une détection                  </div> </a>                                            </div> <div class=\"swiper-slide\" role=\"group\" aria-roledescription=\"slide\"> <a href=\"https://opunaise.com/actualites/comment-nous-formons-nos-chiens-detecteurs-de-punaises-de-lit-vivantes/\">              <div class=\"elementor-carousel-image\" role=\"img\" aria-label=\"détection puce de lit\" style=\"background-image: url(\"https://opunaise.com/wp-content/uploawasds/2024/03/WhatsApp-Image-2024-03-04-a-12.51.10_54e2742e.jpg\";)\"> </div> <div class=\"elementor-carousel-image-overlay e-overlay-animation-fade\"> Comment Nous Formons Nos Chiens                 </div> </a>                                            </div> <div class=\"swiper-slide\" role=\"group\" aria-roledescription=\"slide\"> <a href=\"https://opunaise.com/detection-canine-paris/\">         <div class=\"elementor-carousel-image\" role=\"img\" aria-label=\"Les puces de lit sont souvent confondues avec les punaises de lit en raison de leurs piqûres similaires.\" style=\"background-image: url(&#039;https://opunaise.com/wp-content/uploads/2024/03/WhatsApp-Image-2024-03-05-a-15.52.19_3bf46be7-e1721035827639.jpg&#039;)\">";
    const char *pattern = "(https?://[^\"\' \t\n\r>]+\\.(jpg|jpeg|png|gif|bmp)|data:image/[^\"\' \t\n\r>]+)";

    int start;
    int end;
    int len;

    regex_t regex;
    regmatch_t pmatch[2];
    int ret;

    ret = regcomp(&regex, pattern, REG_EXTENDED | REG_ICASE);
    if (ret) {
        return 1;
    }

    while (regexec(&regex, htmlSrcCode, 2, pmatch, 0) == 0)
    {
        start = pmatch[1].rm_so;
        end   = pmatch[1].rm_eo;
        len   = end - start;

        char *match = malloc((sizeof(char)) * (len + 1));
        if (!match)
            break;

        strncpy(match, htmlSrcCode + start, len);
        match[len] = '\0';
        printf("Image trouvée : %s\n", match);

        free(match);

        htmlSrcCode += pmatch[0].rm_eo;
    }

    regfree(&regex);

    return 0;
}