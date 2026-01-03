#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    /* Basic variables needed*/
    char seq[ 10000 ];
    int len;
    int is_valid;
    int last_index;
    int i;
    
    /* Variables for the stop codons */
    char last_n1, last_n2, last_n3;
    int is_TAA, is_TAG, is_TGA;
    
    /* Variables for the codons in the middle part */
    char mid_n1, mid_n2, mid_n3;
    int mid_TAA, mid_TAG, mid_TGA;

    while ( scanf("%s", seq) == 1 )
	 {
           len = strlen(seq);
          /* We first assume that every sequence is a sequence with the characteristics required */ 
           is_valid = 1; 

          /* The length of the sequence has to be multiple of 3 and at least 6 letters (Start and Stop codon required) */
            if ( len < 6 || len % 3 != 0 )
	       {
                 is_valid = 0;
               }

          /* Check for ATG at the start of the sequence */
            if ( is_valid == 1 )
	      {
                if ( seq[0] != 'A' || seq[1] != 'T' || seq[2] != 'G' )
	      {
                is_valid = 0;
             }
         }

        /*  Check for TAA or TAG or TGA at the end of the sequence */
        if ( is_valid == 1 )
	 {
            last_index = len - 3;
            last_n1 = seq[ last_index ];
            last_n2 = seq[ last_index + 1 ];
            last_n3 = seq[ last_index + 2 ];

            is_TAA = ( last_n1 == 'T' && last_n2 == 'A' && last_n3 == 'A' );
            is_TAG = ( last_n1 == 'T' && last_n2 == 'A' && last_n3 == 'G' );
            is_TGA = ( last_n1 == 'T' && last_n2 == 'G' && last_n3 == 'A' );

            if ( is_TAA == 0 && is_TAG == 0 && is_TGA == 0 )
	      {
                is_valid = 0;
              }
         }

        /* Check for NO stop codons in the middle section */
        if ( is_valid == 1 )
	 {
            /* We skip start codon ( start at the 4th place of the sequence ) and stop before the last 3 letters */
            for ( i = 3; i < len - 3; i += 3 )
	      {
                mid_n1 = seq[ i ];
                mid_n2 = seq[ i + 1 ];
                mid_n3 = seq[ i + 2 ];

                mid_TAA = ( mid_n1 == 'T' && mid_n2 == 'A' && mid_n3 == 'A' );
                mid_TAG = ( mid_n1 == 'T' && mid_n2 == 'A' && mid_n3 == 'G' );
                mid_TGA = ( mid_n1 == 'T' && mid_n2 == 'G' && mid_n3 == 'A' );
		
		/*In case we find a stop codon in the middle of the sequence*/ 
                if ( mid_TAA == 1 || mid_TAG == 1 || mid_TGA == 1 )
		  {
                    is_valid = 0; 
                  }
              }
         }

        /* Final Result */
        if ( is_valid == 1 )
	   {
            printf( "THIS IS A SEQUENCE WITH THE CHARACTERISTICS REQUIRED\n" );
           }
        else
	   {
            printf( "THIS SEQUENCE IS NOT A TYPICAL PROKARYOTIC CODING SEQUENCE\n" );
           }
    }
}
