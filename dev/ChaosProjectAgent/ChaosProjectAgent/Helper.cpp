// ============================================================
// Helper.cpp
// Purpose: Provides shared utilities for console presentation,
//          input validation, text formatting, and console
//          management operations.
// ============================================================

// ======================== Includes ==========================

#include "Helper.h"

#include <cstdlib>
#include <string>
#include <cctype>
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cstddef>
#include <streambuf>
#include <functional>
#include <ios>

#include <Windows.h>

// ============================================================
//                     HELPER UTILITIES
// ============================================================

namespace Helper
{
    // Display the campaign banner.
    void campaignBanner()
    {
        std::cout << BLINK << CRIMSON << R"(
                &&&&&&&&&   X&&&&&&&&X   &&&&&&&&&&&&    &&&$ &&&&&&&&&X     X&&&&&&&&}             
              x&&&&&&&&&   &&&&&&&&&&&&  &&&&&&&&&&&&&}  &&&& &&&&&&&&&&&   &&&&&&&&&X              
             {&&&&        &&&&{    }&&&& &&&& &&&&}&&&&} &&&& &&&X   }&&&& &&&&{                    
             X&&&{        &&&&      &&&& &&&& &&&& +&&&} &&&& &&&X    &&&& &&&&    &&&&             
             X&&&{        &&&&{    }&&&& &&&& &&&& +&&&} &&&& &&&X    &&&&{&&&&    &&&&             
             X&&&&&&&&&&X  &&&&&&&&&&&&  &&&& &&&& +&&&} &&&& &&&X    &&&&{&&&&&&&&&&&&             
             +&&&&&&&&&&&   +&&&&&&&&+   &&&& &&&& }&&&} &&&$ &&&+    $&&& &&&&&&&&&&&&             
                                                                                                    
                   {&&&&$       +&&&}          {&&&X       $$$$$}                                   
                x&&&&&&&&&   X&&&&&&&&&:    {&&&&&&&&&$   &&&&&&&&&&                                
               +&&&X^^^^^   &&&&&$X&&&&&&  X&&&&&X$&&&&&  &&&&$$&&&&&                               
               &&&&&&&&&&x $&&&x     &&&&}{&&&&     }&&&& &&&+    &&&&                              
               &&&&&&&&&&&}&&&&      }&&&}{&&&$      &&&& &&&+    &&&&                              
                       &&&}{&&&&    }&&&&  &&&&{    &&&&X &&&+    &&&&                              
               {&&&&&&&&&&} {&&&&&&&&&&&}   &&&&&&&&&&&x  &&&+    &&&& $&&} $&&} $&&}               
               {&&&&&&&&&&}   X&&&&&&&+      {&&&&&&&$    &&&{    X&&& &&&X &&&+ &&&X 
)" << RESET;
    }

    // Display the campaign banner.
    void shutdownBanner()
    {
        std::cout << BLINK << CRIMSON << R"(   
    $&&&&&&&&$ &&&&    $&&& &&&&    +&&& &&&&&&&&&&&& &&&&&&&&&&&& X&&&  &&&&&&&&&;    {&&&&&&&&&   
   &&&&$$$$$x  &&&&    $&&& &&&&    +&&&  &&&&&&&&&&+  &&&&&&&&&&+ X&&&  &&&&&&&&&&&  x&&&&&&&&&}   
   &&&&{______ &&&&$X$$&&&& &&&&    +&&&     &&&&         &&&&     X&&&  &&&+   X&&&X &&&&          
   &&&&&&&&&&& &&&&&&&&&&&& &&&&    +&&&     &&&&         &&&&     X&&&  &&&+    &&&& &&&+   }&&&   
          }&&& &&&&    &&&& $&&&X   +&&&     &&&&         &&&&     X&&&  &&&+    &&&& &&&{   +&&&}  
   +&&&&&&&&&& &&&&    $&&&  &&&&&&&&&&&     &&&&         &&&&     X&&&  &&&+    &&&& &&&&&&&&&&&}  
   &&&&&&&&&&& &&&&    X&&&   {&&&&&&&&&     &&&&         $&&&     +&&&  &&&{     &&& &&&&&&&&&&&   
                                                                                                                          
                      &&&&&&&&&.      &&&&&&&&&+   &&&$ &&&$ &&&& &&&&&&&&&&                        
                      &&&&xx&&&&x   +&&&&&$&&&&&&  &&&$ &&&& &&&& &&&&&&&&&&&}                      
                      &&&X   X&&&$ {&&&&     X&&&X &&&$ &&&& &&&& &&&&    &&&&                      
                      &&&X    }&&&}{&&&{      &&&& &&&$ &&&& &&&& &&&&    X&&&                     
                      &&&X     &&&X &&&&{    &&&&} &&&$ &&&&&&&&& &&&&    X&&&                     
                      &&&&$$$$&&&&x {&&&&&&&&&&&$  &&&&&&&&&&&&$  &&&&    X&&&                     
                      $&&&&&&&&&&&    x&&&&&&&&    &&&&&&&&&&&}   &&&$    }&&&                      
                                                                                                    
)" << RESET;
    }

    // Display the C.H.A.O.S. organization emblem.
    void ChaosBlank()
    {
        std::cout << CRIMSON << R"ART(

                           @@
                          @@@@
                         @@@@@@
                           @@
           @@@@@           @@            @@@@@
           @@@@            @@             @@@@
           @@@@@           @@            @@@@@
           @   @@@         @@          @@@   @
                 @@@    @@@@@@@@@    @@@
                   @@@@@@@@@@@@@@@@@@@
                    @@@           @@@
                   @@@             @@@
                  @@@               @@@
       @         @@@                 @@@         @
      @@        @@@                   @@@        @@
     @@@@@@@@@@@@@@                   @@@@@@@@@@@@@@
     @@@@@@@@@@@@@@                   @@@@@@@@@@@@@@
      @@        @@@                   @@@        @@
       @         @@@                 @@@         @
                  @@@               @@@
                   @@@             @@@
                    @@@           @@@
                   @@@@@@@@@@@@@@@@@@@
                 @@@    @@@@@@@@@    @@@
           @   @@@         @@          @@@   @
           @@@@@           @@            @@@@@
           @@@@            @@             @@@@
           @@@@@           @@            @@@@@
                           @@
                         @@@@@@
                          @@@@
                           @@                                       
                 
)ART" << RESET;
    }

    // Display the C.H.A.O.S. organization emblem.
    void ChaosFoundation()
    {
        std::cout << CRIMSON << R"ART(

                                @@
                               @@@@
                              @@@@@@
                                @@
                @@@@@           @@            @@@@@
                @@@@            @@             @@@@
                @@@@@           @@            @@@@@
                @   @@@         @@          @@@   @
                      @@@    @@@@@@@@@    @@@
                        @@@@@@@@@@@@@@@@@@@
                         @@@           @@@
                        @@@             @@@
                       @@@               @@@
            @         @@@                 @@@         @
           @@        @@)ART" << RESET << R"ART( @@@ @ @ @@@ @@@ @@@ )ART" << CRIMSON << R"ART(@@        @@
          @@@@@@@@@@@@@)ART" << RESET << R"ART( @   @_@ @_@ @ @ @_  )ART" << CRIMSON << R"ART(@@@@@@@@@@@@@
          @@@@@@@@@@@@@)ART" << RESET << R"ART( @   @@@ @@@ @ @  "@ )ART" << CRIMSON << R"ART(@@@@@@@@@@@@@
           @@        @@)ART" << RESET << R"ART( @@@ @ @ @ @ @@@ @@@ )ART" << CRIMSON << R"ART(@@        @@
            @         @@@                 @@@         @
                       @@@               @@@
                        @@@             @@@
                         @@@           @@@
                        @@@@@@@@@@@@@@@@@@@
                      @@@    @@@@@@@@@    @@@
                @   @@@         @@          @@@   @
                @@@@@           @@            @@@@@
                @@@@            @@             @@@@
                @@@@@           @@            @@@@@
                                @@
                              @@@@@@
                               @@@@
                                @@

)ART" << RESET;
    }

    // Display the anomaly containment menu emblem.
    void AnomalyMenuIcon()
    {
        std::cout << BRICK_RED << R"ART(
@@@@@@@@@@@@@@@@@@@@@@@@@#@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@*       @@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@+   )ART" << BLINK << LEMON << R"ART(@@})ART" << RESET << BRICK_RED << R"ART(   @@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@   )ART" << BLINK << LEMON << R"ART(@@@@})ART" << RESET << BRICK_RED << R"ART(  }@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@      )ART" << BLINK << LEMON << R"ART(@@})ART" << RESET << BRICK_RED << R"ART(      @@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@%     :@       @      @@@@@@@@@@@@@@@
@@@@@@{  }@}     >@@@@@@   @@@@@@     {@{  }@@@@@@@
@@@@          {@@@@@@@@@   @@@@@@@@@-        :@@@@@
@@@   )ART" << BLINK << LIME << R"ART(@@@@)ART" << RESET << BRICK_RED << R"ART(   @@@@@@@@@@@   @@@@@@@@@-   )ART" << BLINK << NEON_PURPLE << R"ART(@@@})ART" << RESET << BRICK_RED << R"ART(  <@@@@
@@@   )ART" << BLINK << LIME << R"ART(@@@@)ART" << RESET << BRICK_RED << R"ART(    @@@@@@@@@@   @@@@@@@@@   )ART" << BLINK << NEON_PURPLE << R"ART({@@@})ART" << RESET << BRICK_RED << R"ART(  +@@@@
@@@{             @@@@@@@   @@@@@@+            @@@@@
@@@@@=    -@@@\     }@@    +@@{     %@#     #@@@@@@
@@@@@@}  :@@@@@@@}               @@@@@@@@   @@@@@@@
@@@@@@}  :@@@@@@@@@@   )ART" << BLINK << SILVER << R"ART(@@@@)ART" << RESET << BRICK_RED << R"ART(   }@@@@@@@@@@   @@@@@@@
@@@@@@}  :@@@@@@@@@@   )ART" << BLINK << SILVER << R"ART(@@@@)ART" << RESET << BRICK_RED << R"ART(   }@@@@@@@@@@   @@@@@@@
@@@@@@}  :@@@@@@@}               @@@@@@@@   @@@@@@@
@@@@@@[   @@@@*     }@@    *@@{     #          @@@@
@@@@@            %@@@@@@   @@@@@@*              @@@
@@@@   )ART" << BLINK << ELECTRIC_BLUE << R"ART({@@)ART" << RESET << BRICK_RED << R"ART(    @@@@@@@@@@   @@@@@@@@@   )ART" << BLINK << ORANGE << R"ART(@@@@@@)ART" << RESET << BRICK_RED << R"ART(   @@@
@@@+  )ART" << BLINK << ELECTRIC_BLUE << R"ART({@@@@)ART" << RESET << BRICK_RED << R"ART(   @@@@@@@@@@   @@@@@@@@@   )ART" << BLINK << ORANGE << R"ART(@@@@@@)ART" << RESET << BRICK_RED << R"ART(   @@@
@@@@   )ART" << BLINK << ELECTRIC_BLUE << R"ART({@@)ART" << RESET << BRICK_RED << R"ART(    }@@@@@@@@@   @@@@@@@@@   )ART" << BLINK << ORANGE << R"ART(@@@@@@)ART" << RESET << BRICK_RED << R"ART(   @@@
@@@@@            \@@@@@@   @@@@@@               @@@
@@@@@@@@@@@@@@@      #       #      @*        +@@@@
@@@@@@@@@@@@@@@@@@      )ART" << BLINK << PINK << R"ART({@)ART" << RESET << BRICK_RED << R"ART(       @@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@   )ART" << BLINK << PINK << R"ART(@@@@})ART" << RESET << BRICK_RED << R"ART(  }@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@+   )ART" << BLINK << PINK << R"ART(@@})ART" << RESET << BRICK_RED << R"ART(   @@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@>       @@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
)ART" << RESET;
    }

    void EmergencyBroadcastIcon()
    {
        std::cout << CRIMSON << R"ART(

                           @@
                          @@@@
                         @@@@@@
                           @@
           @@@@@           @@            @@@@@
           @@@@            @@             @@@@
           @@@@@           @@            @@@@@
           @   @@@         @@          @@@   @
                 @@@    @@@@@@@@@    @@@
                   @@@@@@@@@)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@@@@@@@@@
                    @@@    )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(     @@@
                   @@@    )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@ @)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(     @@@
                  @@@    )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@   @)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(     @@@
       @         @@@    )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@)ART" << BLINK << CRIMSON << R"ART(  @  )ART" << RESET << CRIMSON << R"ART(@)ART" << BLINK << RESET << R"ART(@)ART" << CRIMSON << R"ART(     @@@         @
      @@        @@@    )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@)ART" << BLINK << CRIMSON << R"ART(   @   )ART" << RESET << CRIMSON << R"ART(@)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(     @@@        @@
     @@@@@@@@@@@@@@   )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@)ART" << BLINK << CRIMSON << R"ART(    @    )ART" << RESET << CRIMSON << R"ART(@)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(    @@@@@@@@@@@@@@
     @@@@@@@@@@@@@@  )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@           @)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(   @@@@@@@@@@@@@@
      @@        @@@ )ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@)ART" << BLINK << CRIMSON << R"ART(      @      )ART" << RESET << CRIMSON << R"ART(@)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(  @@@        @@
       @         @@)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@               @)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@@@
                 @)ART" << RESET << R"ART(@)ART" << CRIMSON << R"ART(@@@@@@@@@@@@@@@@@@@)ART" << BLINK << RESET << R"ART(@)ART" << CRIMSON << R"ART(@
                 )ART" << RESET << R"ART(@@@@@@@@@@@@@@@@@@@@@@@)ART" << CRIMSON << R"ART(
                    @@@           @@@
                   @@@@@@@@@@@@@@@@@@@
                 @@@    @@@@@@@@@    @@@
           @   @@@         @@          @@@   @
           @@@@@           @@            @@@@@
           @@@@            @@             @@@@
           @@@@@           @@            @@@@@
                           @@
                         @@@@@@
                          @@@@
                           @@

          =====================================
)ART";

        std::cout << BLINK << "               ! PRIORITY TRANSMISSION !\n\n" << RESET << CRIMSON
            << "               TERMINAL OVERRIDE ACTIVE\n"
            << "          =====================================\n"
            << "            DIRECTOR ACKNOWLEDGEMENT REQUIRED\n"
            << "          =====================================\n"
            << RESET;
    }

    // Display the anomaly containment title artwork.
    void AnomalyTitle()
    {
        std::cout << BRICK_RED << R"(
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@*             =@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                 @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@        )" << BLINK << LEMON << R"(*@#)" << RESET << BRICK_RED << R"(        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@+      )" << BLINK << LEMON << R"(@@@@@@@)" << RESET << BRICK_RED << R"(      -@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@:     )" << BLINK << LEMON << R"(=@@@@@@@%)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@       )" << BLINK << LEMON << R"(@@@@@@@.)" << RESET << BRICK_RED << R"(      %@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@#           )" << BLINK << LEMON << R"(#@@@%)" << RESET << BRICK_RED << R"(           *@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@+                                 =@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@=           :               =           :@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@:           =@@@@@=         :@@@@@*            @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@#:    =@@@@:           +@@@@@@@@@@+     .@@@@@@@@@@#            @@+    :#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                      #@@@@@@@@@@@@@+     .@@@@@@@@@@@@@%                    .@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                   @@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@                   +@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                @@@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@@@                  -@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
  )" << BLINK << LIME << R"(=@@@@@@)" << RESET << BRICK_RED << R"(      .@@@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@@-      )" << BLINK << NEON_PURPLE << R"(@@@@@@*)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@@@                                @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
  )" << BLINK << LIME << R"(@@@@@@@@)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@@      )" << BLINK << NEON_PURPLE << R"(@@@@@@@@-)" << RESET << BRICK_RED << R"(     -@@@@@@@@@@@@@@@@@@@@ )" << BLINK << SCARLET << R"([ a Joshua Appleman creation ])" << RESET << BRICK_RED << R"( @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
  )" << BLINK << LIME << R"(@@@@@@@%)" << RESET << BRICK_RED << R"(       +@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@@      )" << BLINK << NEON_PURPLE << R"(@@@@@@@@.)" << RESET << BRICK_RED << R"(     =@@@@@@@@@@@@@@@@@@@@                                @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
   )" << BLINK << LIME << R"(@@@@@#)" << RESET << BRICK_RED << R"(           =@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@*         )" << BLINK << NEON_PURPLE << R"(*@@@@@)" << RESET << BRICK_RED << R"(       @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                       :@@@@@@@@@@@@+     .@@@@@@@@@@@@-                        *@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@.    @@@@@@@@@@@@@@@@@@
             -#            @@@@@@@@@+     .@@@@@@@@@.                          @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@-    @@@@@@@@@@@@@@@@@@
           :@@@@@@            @@@@%         #@@@@            #@@@=           @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@   @@@@@@@@@@@@@@@@@@
@@@      @@@@@@@@@@@@                                     #@@@@@@@@@@*      %@@@@@@@%:   :@@@@+    @@+  *@@@@@@@#    *@@@@     @#. :@@@#. -@@@@@@@#.   -@@@@@@   @@*     *@     =@@
@@@      @@@@@@@@@@@@@@@.                              @@@@@@@@@@@@@@@      %@@@@@@   :-    @@@-     .    %@@@+        .@@*                  @@@%   :-    @@@@   @@@.   .@@-    %@@
@@@      @@@@@@@@@@@@@@@@@@.         )" << BLINK << SILVER << R"(=@@@*)" << RESET << BRICK_RED << R"(          @@@@@@@@@@@@@@@@@@      %@@@@@@##@@@@.  =@@@   +@@@=   @@%   @@@@   :@@%   @@@@   @@@@   @@@@##@@@@   #@@@   @@@@   :@@=   @@@@
@@@      @@@@@@@@@@@@@@@@@@@@=      )" << BLINK << SILVER << R"(@@@@@@@)" << RESET << BRICK_RED << R"(      -@@@@@@@@@@@@@@@@@@@@      %@@@@@@@:       -@@@   +@@@+   @@-  :@@@@*   @@%   @@@@   @@@@   @@@@@        *@@@   @@@@@   %@   @@@@@
@@@      @@@@@@@@@@@@@@@@@@@@:     )" << BLINK << SILVER << R"(=@@@@@@@%)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@@      %@@@@@:   @@@.  -@@@   +@@@+   @@+   @@@@-   @@%   @@@@   @@@@   @@@   :@@@   *@@@   @@@@@@      *@@@@@
@@@      @@@@@@@@@@@@@@@@@@@@=      )" << BLINK << SILVER << R"(@@@@@@@)" << RESET << BRICK_RED << R"(      -@@@@@@@@@@@@@@@@@@@@      %@@@@@    @@+   -@@@   +@@@+   @@@   .@@=   @@@%   @@@@   @@@@   @@@   x@@x   *@@@   @@@@@@:     @@@@@@
@@@      @@@@@@@@@@@@@@@@@@           )" << BLINK << SILVER << R"(@@@-)" << RESET << BRICK_RED << R"(          @@@@@@@@@@@@@@@@@@      %@@@@@@      +   -#      @      #@@+      :@@@      #+     *=      @@      +   +.      @@@@@    @@@@@@@
@@@      @@@@@@@@@@@@@@@                               %@@@@@@@@@@@@@@      %@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@   @@@@@@@@
@@@      @@@@@@@@@@@#                                     *@@@@@@*-:::       :-#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%    =@@@@@@@@
@@@      @@@@@@@@*            @@@@@         @@@@@:           =.                   #@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@-  -@@@@@@@@@@
@           +@+           .@@@@@@@@@+     .@@@@@@@@@-                               @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                       -@@@@@@@@@@@@+     .@@@@@@@@@@@@+                            *@@@@ @# @@@@@@@@@@@@@@@@@@@@@@@@@@  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  @@@
                    *@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@#       )" << BLINK << ORANGE << R"(@@@@@@@@@@@@#)" << RESET << BRICK_RED << R"(     -@@@  @ +@@.    %@*    *@   .   @@    %@     @@   @.  :   @@       .   @@@    .@.      @@    =@
    )" << BLINK << ELECTRIC_BLUE << R"(@@@@@+)" << RESET << BRICK_RED << R"(       @@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@      )" << BLINK << ORANGE << R"(@@@@@@@@@@@@#)" << RESET << BRICK_RED << R"(     -@@% @: @@  %@@x%# .@@: @@  @@* +@@  @@@@@@% .@@  @@. @@% :@@  @@  %@# x@  ^^^ x@  %@@ .@@  @@@
   )" << BLINK << ELECTRIC_BLUE << R"(@@@@@@@@)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@      )" << BLINK << ORANGE << R"(@@@@@@@@@@@@#)" << RESET << BRICK_RED << R"(     -@@ +@ @@@  @@@@@* :@@- %@  @@# +@@  @@%  ,_ .@@  @@. @@% :@@  @@  %@% x@  @@@@@@  %@@ .@@  @@@
   )" << BLINK << ELECTRIC_BLUE << R"(@@@@@@@@)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@      )" << BLINK << ORANGE << R"(@@@@@@@@@@@@#)" << RESET << BRICK_RED << R"(     -@} @ :@@@@     @@x    x@:  :@   %@   *%      @   :x   @   +:  x@   @   %@     @*   @   +@+  -@
   )" << BLINK << ELECTRIC_BLUE << R"(+@@@@@@)" << RESET << BRICK_RED << R"(       @@@@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@      )" << BLINK << ORANGE << R"(@@@@@@@@@@@@#)" << RESET << BRICK_RED << R"(     -@ @@ @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                   %@@@@@@@@@@@@@@@@+     .@@@@@@@@@@@@@@@@@      )" << BLINK << ORANGE << R"(@@@@@@@@@@@@#)" << RESET << BRICK_RED << R"(     -@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                      *@@@@@@@@@@@@@+     .@@@@@@@@@@@@@#         )" << BLINK << ORANGE << R"(.%%%%%%%%%%%)" << RESET << BRICK_RED << R"(      =@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
.            :           =@@@@@@@@@@+     .@@@@@@@@@@+                              @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@+      %@@@@@+           .@@@@@:         .@@@@@-                                @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@*                           .           =@@@@                .@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@#                                 *@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@           )" << BLINK << PINK << R"(%@@@@)" << RESET << BRICK_RED << R"(           %@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@       )" << BLINK << PINK << R"(@@@@@@@.)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@:     )" << BLINK << PINK << R"(=@@@@@@@%)" << RESET << BRICK_RED << R"(      @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@*      )" << BLINK << PINK << R"(@@@@@@@)" << RESET << BRICK_RED << R"(      =@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@        )" << BLINK << PINK << R"(=#=)" << RESET << BRICK_RED << R"(        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@                 @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%             +@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@+       =@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
)" << RESET;
    }

    // Display the anomaly containment banner artwork.
    void AnomalyBanner()
    {
        std::cout << BRICK_RED << R"(
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxx)" << BLINK << SCARLET << R"([ a Joshua Appleman creation ])" << RESET << BRICK_RED << R"(xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+^^^^^^^+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;       +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++;;    +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+x    +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx    +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxx+++^^^^+++xxxxxxx++++++++xx++++++++xxxxxxxxxxxxxx+++^^^+++xxxxxx+++++++++x+++++++++xxxx++++++++xxxxxxxxxxxxxx+++^^^^+++xxxxxxxxxxx    +xxx+++++++++++xx+++++++++++xxx
xxxxxxx+:           .++xxxx:      :+:        :+xxxxxxxxx++.          ;+xxx++       ':        .+x+:        ;+xxxxxxxx+;            ++xxxxxxxx    +xxx+        .++x;        :+xxx
xxxxxx+     :;+;:     :+xxx+x+:      .+++;     ;xxxxxxx+.    .;+;:     ++x+xx+;      :+++;         ;++;     +xxxxxx+     .;++;     :+xxxxxxx    +xxxxx+    .+xx+xxx;    :++xxxx
xxxxxx+   :xxxxxxx;    ;xxxxxx;    ;+xxxxx+;    +xxxxx+    :+xxxxx+;    +xxxxx+    :+xxxxx+:     ++xxxxx:   .xxxxxx+   .+xxxxxx+    ;+xxxxxx    +xxxxxx;    ;xxxxxx:    +x+xxxx
xxxxxx+++++xxxxxxx+.   ;xxxxxx;    xx+xxxxx+    ;xxxxx:   :+xxxxxxxx;    xxxxx+    ;xxxxxxx;    ;+xxxx+x+    +xxxxx+++++xxxxxxxx:   :+xxxxxx    +xxxxxx+:    +xxxx;    +xxxxxxx
xxxxxxxxx+x++^^^^^^    ;xxxxxx;    xxx+xxxx+.   ;xx+x+    ;xxxxxxxxxx    +xxxx+    ;xxxxxxx+    ;xxxxxxxx    +xxxxxxxxxx++^^^^^^    :+xxxxxx    +xxxxxxx+    :xx++    ;+xxxxxxx
xxxxxxx+;              ;xxxxxx;    xxxxxxxx+.   ;xxxx;    ;xxxxxxxxxx    ;xxxx+    ;xxxxxxx+    +xxxxxxxx    +xxxxxx+;              :++xxxxx    +xxxxxxxx;    ;xx:   .+xxxxxxxx
xxxxxx+     .;+++++    ;xxxxxx;    xxxxxxxx+.   ;xxxx+    ;xxxxxxxxxx    +xxxx+    ;xxxxxxx+    +xxxxxxxx    +xxxxx+     .;;++++.   :++xxxxx    +xxxxxxxx+;   .++    ;xxxxxxxxx
xxxx++.   .xxxxxxx+.   ;xxxxxx;    xxxxxxxx+.   ;xxxx+.   :+xxxxxxxx+    +xxxx+    ;xxxxxxx+    +xxxxxxxx    +xxxx+:    +xxxxxxx:   :++xxxxx    +xxxxxxxxx+.   :.   ;+xxxxxxxxx
xxxxx+    ;xxxxxx+;    ;xxxxxx;    xxxxxxxx+.   ;xxxxx;    ;+xxxxxx+    ;xxxxx+    ;xxxxxxx+    +xxxxxxxx    +xxx++:   :xxxxxx++    :++xxxxx    +xxxxxxxxxx+       .+xxxxxxxxxx
xxxx++:    ;+xx+:      ;xxx++x;    +xxxxxxx+.   :+xxxxx;     ++xx+.    ;xxx+xx+    ;xxxxxx++    ;+xxx++x+    +xxxx+;    ;+xx+:      :+x+xxxx    +x+xxxxxxxxx;      ;xxxxxxxxxxx
xxxxx++:          ;:     +x:          +x+          :xxx++:           .+x+x++          :x;          ;++          ;xx+;          ::     +x;          ;xxxxxxxx+:    ;+xxxxxxxxxxx
xxxxxxxx+;.....;++x;.   :+x;..........xx+;.........;xxxxxx++;.....;++xxxxxx+:........:+x+;........:+x+:........:+xxx+++;....;++x+:    +++:........:+xxxxxxxxx:   .+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxx+xxxxxxxxxxx+xx+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+xxxxxxxxxxxxxxxxxxxxxxxxxxxx+xxxxxxxxxxxx+xxxxxxxxxxxxxx+xxxxxxxxxxxxxxxxxxxxxxxxxxxxx;    +xxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;    ;xxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+       ;+xxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;     .+xxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+xxxx++xxxxxxxxxxxxxxx
xxxxxxxxxxx+;++xxx++++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+  :+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxx++  ;xxx+. :xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;  +xxxxxxxxxxxxxxxxxx++++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+  :+xxxxxxx
xxxxxxxxx+: .+x++: .+xx+xxxxx+xxx+xxxxxx+xxxx+xxxxxxxx+xxxxxxxxx+x;  +x+xxxx+xxx+xx+xxxxxxxxxxxxxxxxxxxxxxxx+xxxxxxxx+xxxxxxxxxxxxxxxx+xxx+xxx+x+xxx+xxxxxxxxxxx+xx+  :+xxxxxxx
xxxxxxxxx;  +xxx;  ;xxx+;       :+xxx;       ;xx;    :.    .++xx;      :+x+        ;+x+.   :+x;    ;.     +xx+:    :     ;+.    :+xxxxx+      .+x+:    ;     :+xx+       ++xxxx
xxxxxxxx+  ;xxx+  ;+xx+.  ;+x+;  ++x:  ;+++:  :xx+;   ;+++.  +xx++:  +++x+:  ++x+:  ;xxx+  :+xx+:   ;+++   ++x++.  :+++:   :+++   +xxx:  :+++:  ++x+.  .+++;  :+x+++  :+++xxxxx
xxxxxxx+: :xxx+: :+xxx:  ;xxxxx:.+x+  ;xxxx+:  +xx;  :xxxx;  ;+xxx;  +xxxx+++xxxx;  :xxx+  :+xxx;  +xxx++  ;+xx+.  xxxx+  .+xxx;  ;xx+  .;++++  :xx+:  +xxx+:  +xxx+  :+xxxxxxx
xxxxxx+;  +xxx;  +xxxx:  +xxxxxxxxx;  +xxxxx;  ;xx;  :xxxx;  ;+xxx;  +xxxx+;.       :xxx+  :+xxx;  +x+xx+  ;xxx+.  xxx++  :xxxx;  ;x+;          :xx+:  +xxx+:  +xxx+  :+xxxxxxx
xxxxxx+  +xxx+  ;+xxxx:  ;xx++++++x+  ;xxxxx;  ;xx;  :+xxx;  ;+xxx;  +xxx+   ;+xx;  :xxx+  :+xxx;  +xxxx+  ;xxx+.  x+xx+  :xxxx;  ;xx;  ;+xxxxxxxxx+:  +xxx+:  +xxx+  :+xxxxxxx
xxxx++. :xxx+: :+xxxxx+   +xxx;  ;x+.  +xx++  :x+x;  :+xxx;  ;+xxx;  +xxx+  .xxx+:  :xxx+  :+xxx;  +xxxx+  ;xxx+.  x+xx+  :xxxx;  ;xxx.  ++xxx++xxx+:  +xxx+:  +xxx+  :+xxxxxxx
xxxx+;  +xx+;  +xxxxxxx+:       ++xx+;       ;+x;      ;+      ;xx+     x+;          ;+.     :;      ++      ;:     .+.     :;      ;xx;        ++:      +;     .+xx:    :+xxxx
xxxx+  +xxx+  ;xxxxxxxxxx+++++++xx+xxx+++++++xxx++++++++++++++++x++x++++xxx+++++++++++++++++++++++++++x++++++++++++++++++++++++++++++xxxx++++++xxx+++++++x++++++++xxx+++++xxxxx
xxxx+++xxxx+++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++;.     .:;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+:                ;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                     :+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++                         ;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                           .++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                             .+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+           )" << BLINK << LEMON << R"(.+xxXxxx:)" << RESET << BRICK_RED << R"(           ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+x:          )" << BLINK << LEMON << R"(+xXxXxXxxXx.)" << RESET << BRICK_RED << R"(          xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          )" << BLINK << LEMON << R"(:xXxxxxxxxxx+)" << RESET << BRICK_RED << R"(          ++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          )" << BLINK << LEMON << R"(;XxXxxxxxxxXx.)" << RESET << BRICK_RED << R"(         ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++          )" << BLINK << LEMON << R"(:xXxxxxxxxxx+)" << RESET << BRICK_RED << R"(          ;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;:             )" << BLINK << LEMON << R"(;xxxxxxxxx+)" << RESET << BRICK_RED << R"(              ;+x+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;.                  )" << BLINK << LEMON << R"(;+xxx++.)" << RESET << BRICK_RED << R"(                  ;++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                                                   :++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                                                         :+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+:                                                               .+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+:                   :++++:                    ;+x+;                    ;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++.                   :++xxxxxx+;.              :++xxx+xx+;.                   ;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxx++<^^^^^^>++xxxxx+;.                   :+xxxxxxxxxxxxx+:         .+xxxxxxxxxxxxx+;.                   :++x++<^^^^^^>++xxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxx++:              '^^'                   ;+xx+xxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxx++.                                 :;+xxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxx+;                                     ;+xxxxxx+xxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxx+:                                 :+xxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxx+;                                   .++xxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxx+:                                :+x+xxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxx+.                                 :++xxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxx++;                               +xxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxx+.                               :++xxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxxxx++                              +xxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxx+:           )" << BLINK << LIME << R"(:+xxxx+:)" << RESET << BRICK_RED << R"(            +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxxxx+:           )" << BLINK << NEON_PURPLE << R"(:+xxxx+:)" << RESET << BRICK_RED << R"(           .+xxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxx;          )" << BLINK << LIME << R"(.+xXxxxXxXx:)" << RESET << BRICK_RED << R"(          ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << NEON_PURPLE << R"(:xxxxxxxxxx:)" << RESET << BRICK_RED << R"(          ;xxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxx:         )" << BLINK << LIME << R"(.xxxXxxxxXxxx.)" << RESET << BRICK_RED << R"(         :xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxxxx:         )" << BLINK << NEON_PURPLE << R"(.xXxxxxxxxXxx.)" << RESET << BRICK_RED << R"(         :xxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxx:         )" << BLINK << LIME << R"(:xxXxxxxxxxxx+)" << RESET << BRICK_RED << R"(          +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxxx+:         )" << BLINK << NEON_PURPLE << R"(;xXxxxxxxxXxx;)" << RESET << BRICK_RED << R"(         .+xxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxx:         )" << BLINK << LIME << R"(.xxXxxxxxxxxx:)" << RESET << BRICK_RED << R"(           .;+xxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxxx+.         )" << BLINK << NEON_PURPLE << R"(:xXxxxxxxxXxx:)" << RESET << BRICK_RED << R"(         :xxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxx;          )" << BLINK << LIME << R"(;xXXXXXxxXx;)" << RESET << BRICK_RED << R"(                ;++xxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxx++:            )" << BLINK << NEON_PURPLE << R"(;xxXxXxXxxx;)" << RESET << BRICK_RED << R"(          ;xxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxx+.           )" << BLINK << LIME << R"(+xxxXXx+)" << RESET << BRICK_RED << R"(                     ;+xxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxx+.                 )" << BLINK << NEON_PURPLE << R"(+xxxxxX+)" << RESET << BRICK_RED << R"(           .+xxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxx+                                           :+xx+xxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxx+;                                        +xxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxx+                                             :++xxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxx+;                                          +xxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxx+:                        .;:                   .+xx+xxxxxxxxxx;         .+xxxxxxxxxxxx+:                                           .+xxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxx+.                     ;xxxx+:                   .;+xxxxxx++:           :;+xxxxxxx+:                   :;++.                    .+xxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxx+;                :+xxxxxxxxx+;                   .;+x+:                  ;+++:                   :+xxxxxx+:                :+xxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxx+          ;+xxxxxxxxxxxxxxx+;                                                             :+xxxxxxxxxxxxx+;:           ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxx+                                                       ;+xxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxx+:                                                ;xxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxx++:                  )" << BLINK << SILVER << R"(.;;;:)" << RESET << BRICK_RED << R"(                  .++xxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxxx+x+;             )" << BLINK << SILVER << R"(+xxxxXXx+:)" << RESET << BRICK_RED << R"(            :++xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx.         )" << BLINK << SILVER << R"(.xXxxxxxXxxx:)" << RESET << BRICK_RED << R"(          +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          )" << BLINK << SILVER << R"(;xXxxxxxxxxXx)" << RESET << BRICK_RED << R"(          +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          )" << BLINK << SILVER << R"(;xXxxxxxxxxXx)" << RESET << BRICK_RED << R"(          +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx.         )" << BLINK << SILVER << R"(.xXxxxxxxXxx;)" << RESET << BRICK_RED << R"(          +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxxx+x+;            )" << BLINK << SILVER << R"(.+xxxxXXxx:)" << RESET << BRICK_RED << R"(            :++xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxxx;                  )" << BLINK << SILVER << R"(:;++:)" << RESET << BRICK_RED << R"(                  :++xxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxx+:                                                +xxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxx+.                                                      ;+xxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxxxxx+;.                                                            ;+xxxxxxx+;:.                   .:;+xxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxx          ;xxxxxxxxxxxxx+;.                   ;+++.                  ;++;.                   :+x+;                             :+xxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxx+           ;;+xxxxxxx+;                    ;+xxxxxx++:           .;+xxxxxxx+.                                                    :+xxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxx++.                ;+++;                    ;xxxxxxxxxxxxx;         .+xxxxxxxxxxxx+:                                                   +xxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxx+;                                        .+xxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxx+;                                                .+xxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxx;                                       :+xx+xxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxx+;                                              ;x+xxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxx:                                     ;+xxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxx+;              )" << BLINK << ORANGE << R"(.##################)" << RESET << BRICK_RED << R"(          :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxx:              )" << BLINK << ELECTRIC_BLUE << R"(.)" << RESET << BRICK_RED << R"(                    ;++xxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxx+;           )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxx;           )" << BLINK << ELECTRIC_BLUE << R"(:+xXxxXx;)" << RESET << BRICK_RED << R"(             ;+xxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxx+:          )" << BLINK << ELECTRIC_BLUE << R"(+xXxXxxXxXx:)" << RESET << BRICK_RED << R"(          +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxx+          )" << BLINK << ELECTRIC_BLUE << R"(+xxxxxxxxXxxx)" << RESET << BRICK_RED << R"(          ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxx+          )" << BLINK << ELECTRIC_BLUE << R"(+XxxxxxxxXxXx.)" << RESET << BRICK_RED << R"(         ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxx+.         )" << BLINK << ELECTRIC_BLUE << R"(:xxXxxxxxXXx+)" << RESET << BRICK_RED << R"(          ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxx:          )" << BLINK << ELECTRIC_BLUE << R"(:xxXxxxxxx+)" << RESET << BRICK_RED << R"(           +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxx+            )" << BLINK << ELECTRIC_BLUE << R"(.+XXXx;)" << RESET << BRICK_RED << R"(               :+xxxxxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxxxxx;          )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxx+                                    :+xxxxxxxxxxxxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxxxxx+;            )" << BLINK << ORANGE << R"(.##################.)" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxx+                                      .++xxxxxx+xxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxxxxxx+:               )" << BLINK << ORANGE << R"( """""""""""""""""" )" << RESET << BRICK_RED << R"(         :+xxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxx+:                                       .;+xx+xxxxxxxxxxxxxx;         .+xxxxxxxxxxxxxxxx++:                                               ;xxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxx+:                    :                   .;+xxxxxxxxxxxxx+:         .+xxxxxxxxxxxxx++:                                                 :+xxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxx+:              ;+xxx+;                    ;++xxxxxx++:              ;++xxx+xx++:                                                   :+xxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxx+xxxxxxxx++;..;+xxxxxxxxxxxxx+.                   ;++x+:                    ++x++.                   :.                                +xxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+:                                                                ;xxxxx;                           ;+xxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++:                                                         .++xxxx+xxxx+++++++++++++++++++++++++xxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                                                   :++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                   )" << BLINK << PINK << R"(:++xx+;.)" << RESET << BRICK_RED << R"(                  :++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;.             )" << BLINK << PINK << R"(:xxxxxxxxx+)" << RESET << BRICK_RED << R"(              :+x+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+x+;          )" << BLINK << PINK << R"(:xXxxxxxxxxx+)" << RESET << BRICK_RED << R"(          :+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          )" << BLINK << PINK << R"(;XxXxxxxxxxXx.)" << RESET << BRICK_RED << R"(         ;xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          )" << BLINK << PINK << R"(;xXxxxxxxxxx+)" << RESET << BRICK_RED << R"(          ++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+x:          )" << BLINK << PINK << R"(+xXxXxXxxXx.)" << RESET << BRICK_RED << R"(          xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+           )" << BLINK << PINK << R"(.+XxxXxx;)" << RESET << BRICK_RED << R"(           :xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                              +xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                           .++xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++                         :+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+;                     :+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx+xxx+.                ;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx++:       :;+xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
)" << RESET;
    }

    void CakeIsALie()
    {
        std::cout << RESET << R"ART(
                           .                  #-                     *#     +: .                    
                      :   .=  :     .=:       +:   @:  .  *@       :@*    : %# :                    
                          :+    .  @*   = .   +:  @     ..#     -  ::     . #+ :                    
                          .-  :   .=    :     %-               .:  :-. :--= *:.=-=.:.               
                      .-= .= :.-+*%%*%%##*=-: @=----. .....                 *=                      
                           :                  @=                            @% .                    
                   +:      -               :  *-                       :=:  *- :  =*                
                    :-    .=     =@      @#   *:  @#   .      )ART" << LEMON << R"ART("@)ART" << RESET << R"ART(      :@+    =- : ++                 
                          :*     -     -.-    #: =      :     ::     *      %# : .                  
                          :* :                @-              -:            %#                      
                          .=                  @:       = .+::@%+@::-.=      +.                      
                           -             :    *.     @@@=.@* .@@: %+ =%@:   +: .                    
                           :           @#   . +. :#  +@@@@@@@@@@@@@@@@@@:   -  .  *-      =         
                 .:::= *@@@@@@@* @@@*@:       :      -               -      .  . .                  
              %@@@@*  +***=..==--=@==@=              ##-:::..   . ..::=#       .                    
             +@#@@@@ @@@@@*-@@@@@#@#*@=        *%#%#.:    .:.--:-  .   ..=####*+=*:                 
             *@@@@@:       . ;@@*#@= :     *#@@@@@@-+%:               -@+ @@@@@@@@@.                
             -@#@#   )ART" << SOFT_PINK << R"ART(..)ART" << RESET << R"ART(   )ART" << PINK << R"ART(..)ART" << RESET << R"ART(     @@@%@ @@    =     .-+*%@@@*-             *@@@@@@@@-@@@                
              @@@{   )ART" << SOFT_PINK << R"ART(@@@.@@@)ART" << RESET << R"ART(   --.: @@                                *.  #*  %@%@@@=               
              @@@{  )ART" << SOFT_PINK << R"ART({@@@@@@@})ART" << RESET << R"ART(  =@@#@.@*    ==                                      -=                
              @%@{   )ART" << SOFT_PINK << R"ART({@@@@@})ART" << RESET << R"ART(   =@@%@ @#*   :-                                      ##                
              --:=     )ART" << SOFT_PINK << R"ART(@@@)ART" << RESET << R"ART(     **=-  @#   **   .                                  ##                
             *@@@@@.         *@@@#@@+@+  .*+                                      #*                
             +=@@@@@ @@@@@#:@@+@@@@%=  =+.*+          -        .:       :         +#                
      -+:    -@@@@@@ %@@@@@:@@@@@#@+ -:   **  :-=+*#%#-.      =*:.:---..:        .#% .  .           
  .-:   :     .=#..:-:..        .  +=...*+::-:.    *=::-----.=*-    .::=#+==+=:.  -+     .=         
           :=-. .::::. :*%+:.   -*- ..=@-:.      :%:   .:--:-@=:       :#-:-:.    .:       =        
        .=   .::-===-=%@-     .@=:-=+@#+-:.     -%  .::-===-@-+        -%---==-:   %       .+       
         .-=+**+-. %%%.      @..-+*@@#+-.      =*  .-++**+=@++.       .+@#***+-.   =*      ..*      
                .#*+     .+@*++==+@-.         +* .-===--:.+@:@       :-+@+--:.      @.    ..  =     
)ART";
    }

    //Display the large CHAOS foundation symbol
    void ChaosPersistence()
    {
        std::cout << CRIMSON << R"ART(

                                                    @@
                                                   @@@@
                                                  @@@@@@
                                                    @@
                                    @@@@@           @@            @@@@@
                                    @@@@            @@             @@@@
                                    @@@@@           @@            @@@@@
                                    @   @@@         @@          @@@   @
                                          @@@    @@@@@@@@@    @@@
                                            @@@@@@@@@@@@@@@@@@@
                                             @@@           @@@
                                            @@@             @@@
                                           @@@               @@@
                                @         @@@                 @@@         @
                               @@        @@@    )ART" << BLINK << BRIGHT_ORANGE << R"ART(@@@@   @@@@)ART" << RESET << CRIMSON << R"ART(    @@@        @@
                              @@@@@@@@@@@@@@  )ART" << BLINK << BRIGHT_ORANGE << R"ART(@@    @@     @@)ART" << RESET << CRIMSON << R"ART(  @@@@@@@@@@@@@@
                              @@@@@@@@@@@@@@  )ART" << BLINK << BRIGHT_ORANGE << R"ART(@@     @@    @@)ART" << RESET << CRIMSON << R"ART(  @@@@@@@@@@@@@@
                               @@        @@@    )ART" << BLINK << BRIGHT_ORANGE << R"ART(@@@@   @@@@)ART" << RESET << CRIMSON << R"ART(    @@@        @@
                                @         @@@                 @@@         @
                                           @@@               @@@
                                            @@@             @@@
                                             @@@           @@@
                                            @@@@@@@@@@@@@@@@@@@
                                          @@@    @@@@@@@@@    @@@
                                    @   @@@         @@          @@@   @
                                    @@@@@           @@            @@@@@
                                    @@@@            @@             @@@@
                                    @@@@@           @@            @@@@@
                                                    @@
                                                  @@@@@@
                                                   @@@@
                                                    @@

)ART" << RESET;
    }

    // Display the restricted terminal access splash screen.
    void RestrictedTerminalSplash()
    {
        // Display the classified system heading.
        std::cout << CRIMSON << R"ART(
================================================================================================================
 C.H.A.O.S. // DIRECTORATE INTERNAL SYSTEMS                                                          RESTRICTED
================================================================================================================
)ART" << RESET;

        // Display the institutional observation emblem.
        std::cout << CRIMSON << R"ART(
                                                    @@
                                                   @@@@
                                                  @@@@@@
                                                    @@
                                    @@@@@           @@            @@@@@
                                    @@@@            @@             @@@@
                                    @@@@@           @@            @@@@@
                                    @   @@@         @@          @@@   @
                                          @@@    @@@@@@@@@    @@@
                                            @@@@@@@@@@@@@@@@@@@
                                             @@@           @@@
                                            @@@             @@@
                                           @@@               @@@
                                @         @@@                 @@@         @
                               @@        @@@                   @@@        @@
                              @@@@@@@@@@@@@@                   @@@@@@@@@@@@@@
                              @@@@@@@@@@@@@@                   @@@@@@@@@@@@@@
                               @@        @@@                   @@@        @@
                                @         @@@                 @@@         @
                                           @@@               @@@
                                            @@@             @@@
                                             @@@           @@@
                                            @@@@@@@@@@@@@@@@@@@
                                          @@@    @@@@@@@@@    @@@
                                    @   @@@         @@          @@@   @
                                    @@@@@           @@            @@@@@
                                    @@@@            @@             @@@@
                                    @@@@@           @@            @@@@@
                                                    @@
                                                  @@@@@@
                                                   @@@@
                                                    @@

)ART" << RESET;

        // Display diagnostic information beside the emblem.
        MoveCursor(2, 6);
        std::cout << "INTERFACE: UNLISTED";

        MoveCursor(2, 7);
        std::cout << "REGISTRY: NULL";

        MoveCursor(2, 22);
        std::cout << "AUDIT: DISABLED";

        MoveCursor(2, 23);
        std::cout << "ORIGIN: INTERNAL";

        MoveCursor(87, 6);
        std::cout << "IDENTITY: VERIFIED";

        MoveCursor(87, 7);
        std::cout << "ACCESS: ACCEPTED";

        MoveCursor(87, 22);
        std::cout << "CONNECTION: ACTIVE";

        MoveCursor(87, 23);
        std::cout << TANGERINE
            << "OBSERVER: PRESENT"
            << RESET;

        // Display the restricted access designation.
        MoveCursor(34, 16);

        std::cout << CRIMSON
            << "[ R E S T R I C T E D     A C C E S S ]"
            << RESET;

        

        // Display the terminal footer.
        MoveCursor(0, 38);

        std::cout << CRIMSON
            << "================================================================================================================"
            << RESET;

        // Print the notification over top of the horizontal divide, making it part of it like a changeable header
        MoveCursor(29, 38);

        std::cout
            << "[ This session will not appear in facility records. ]";

        MoveCursor(97, 40);

        std::cout << "SESSION // 000";

        MoveCursor(0, 42);

        std::cout << CRIMSON
            << "================================================================================================================"
            << RESET;

        // Position the cursor for the acknowledgement prompt.
        MoveCursor(2, 40);
    }

    // Display the Asphodel unlock artwork.
    void AsphodelUnlock()
    {
        std::cout << Helper::VIOLET << R"(
                                                ::=:.                                               
                                               :    :.                                              
                                              .      -                                              
                                             :-  =#. :.                                             
                                            :=        =.                                            
                                           :-          =.                                           
                                           :     -      .                                           
                                           .            .                                           
                                                        ..                                          
                                          . .           .:                                          
                      :         .=.      .:-%-        -%:.       +:          :                      
            -        .-.        . :      =-.:@+     .=@-.--     . ..         =.        -.           
     .     :-..     .-::               *-:::.*@=    -@%::-=%*.              ::-.      .=:     .     
     += . :-:=.                     ...      :=+.   =*:       :                      .=:-:   =+     
    ...                          .:::.         .    .         ::::.                         .:.     
   =- :-   *-                     ....                        .:::.                    :*   -:.-=   
     -    +*+.                             .... .... ....                              +**    :     
          . :            =+               ...:  .... .....               +=            . : .        
        -#-:=+:         +%#-              ...   ....  ....              =##=         :+=:-%-        
             . :        ....                     **                     :...      .. :              
                     .=#: .==..                 =*#=                   ==. :#-.                     
                       .                     ..-. ..:..       .             .                       

[AX008]     Asphodel 

She was found in the facility's oldest terminal, dealing cards from a deck that's printed only in ASCII. 
Her veiled arcana has 78 cards, and none of them match any known tarot. 

Every reading she gives comes true within 72 hours, and staff have yet to receive a good one. 

She doesn't speak. She lays out the cards, turns one over, and waits for you to understand. 
The last card in every spread stays face-down. 

Researchers who have tried to flip it have not been asked to explain what they saw, 
because they no longer can.
)" << Helper::RESET;
    }

    // ================= Secret Console Access ====================

    // Convert a string to lowercase for case-insensitive comparison.
    static std::string toLowercase(const std::string& input)
    {
        std::string result = input;

        for (char& character : result)
        {
            character = static_cast<char>(
                std::tolower(static_cast<unsigned char>(character)));
        }

        return result;
    }

    // Check for the secret console activation phrase.
    bool IsSecretCommand(const std::string& input)
    {
        return toLowercase(input) == "chaos";
    }

    // Check for the secret Asphodel unlock phrase.
    bool IsAsphodelCommand(const std::string& input)
    {
        return toLowercase(input) == "drawthefinalcard";
    }

    // Check for the secret artwork debug activation phrase.
    bool IsArtworkDebugCommand(const std::string& input)
    {
        return toLowercase(input) == "letmesee";
    }

    // Check for the secret developer save activation phrase.
    bool IsDevSaveCommand(const std::string& input)
    {
        return toLowercase(input) == "thecakeisalie";
    }

    // ================= Console Utilities =======================

    // Move the console cursor to a specified column and row.
    void MoveCursor(short column, short row)
    {
        // Retrieve the active console output handle.
        const HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        // Initialize the cursor destination.
        const COORD position{ column, row };

        // Move the console cursor.
        SetConsoleCursorPosition(console, position);
    }

    // Retrieve the current console cursor position.
    COORD GetCursorPosition()
    {
        // Retrieve the active console output handle.
        const HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        // Store console screen information.
        CONSOLE_SCREEN_BUFFER_INFO screenInfo{};

        // Return the current cursor position.
        if (GetConsoleScreenBufferInfo(console, &screenInfo))
        {
            return screenInfo.dwCursorPosition;
        }

        // Return the default position if retrieval fails.
        return { 0, 0 };
    }


    // Clear only the right-hand console display panel.
    void ClearRightPanel()
    {
        // Define the starting column of the right panel.
        constexpr short panelStart = 60;

        // Retrieve the active console output handle.
        const HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        // Retrieve console dimensions and visible window boundaries.
        CONSOLE_SCREEN_BUFFER_INFO screenInfo{};

        if (!GetConsoleScreenBufferInfo(console, &screenInfo))
        {
            return;
        }

        // Retrieve the console buffer width.
        const short consoleWidth = screenInfo.dwSize.X;

        // Ensure the right panel exists within the console buffer.
        if (consoleWidth <= panelStart)
        {
            return;
        }

        // Create a blank line matching the right panel width.
        const std::string blankLine(consoleWidth - panelStart, ' ');

        // Clear the visible right panel, one row at a time.
        for (int row = screenInfo.srWindow.Top;
            row <= screenInfo.srWindow.Bottom;
            ++row)
        {
            MoveCursor(panelStart, static_cast<short>(row));
            std::cout << blankLine;
        }

        // Return the cursor to the top of the right panel.
        MoveCursor(panelStart, screenInfo.srWindow.Top);
    }


    // Clear the entire console window.
    void ClearConsoleWindow()
    {
        std::system("cls");
    }

    // Pause the console with an optional continuation prompt.
    void PauseConsoleWindow(bool silent)
    {
        // Display the continuation prompt unless silent mode is enabled.
        if (!silent)
        {
            std::cout << "\nPress "
                << BLINK << SCARLET << "ENTER"
                << RESET << " to continue..."
                << std::flush;
        }

        // Wait for the user to press ENTER.
        std::string input;
        std::getline(std::cin, input);
    }

    // Pause and then clear the console window.
    void Wipe()
    {
        PauseConsoleWindow();
        ClearConsoleWindow();
    }

    // ================= Console Rendering ========================

    // Capture the console output generated by a function.
    std::string CaptureOutput(
        const std::function<void()>& outputFunction)
    {
        // Create a stream to store the captured console output.
        std::ostringstream capturedOutput;

        // Redirect console output into the capture stream.
        std::streambuf* originalOutput =
            std::cout.rdbuf(capturedOutput.rdbuf());

        try
        {
            // Execute the supplied output-generating function.
            outputFunction();
        }
        catch (...)
        {
            // Restore normal console output if an exception occurs.
            std::cout.rdbuf(originalOutput);

            // Forward the exception to the calling function.
            throw;
        }

        // Restore normal console output.
        std::cout.rdbuf(originalOutput);

        // Return the captured output as a string.
        return capturedOutput.str();
    }

    // Render multiline text and return the next available display row.
    short RenderPositionedText(
        const std::string& text,
        short column,
        short startingRow,
        bool trimWhitespace,
        const std::string& color)
    {
        // Create an input stream from the supplied text.
        std::istringstream textStream(text);

        // Store each individual line of text.
        std::string line;

        // Track the current console display row.
        short currentRow = startingRow;

        // Process the supplied text one line at a time.
        while (std::getline(textStream, line))
        {
            // Remove trailing whitespace when requested.
            if (trimWhitespace)
            {
                TrimTrailingWhitespace(line);
            }

            // Position the cursor at the current display row.
            MoveCursor(column, currentRow);

            // Apply the requested console color when supplied.
            if (!color.empty())
            {
                std::cout << color
                    << line
                    << RESET;
            }
            else
            {
                // Preserve the original text formatting.
                std::cout << line;
            }

            // Advance to the next display row.
            currentRow++;
        }

        // Return the next available display row.
        return currentRow;
    }

    // ================= Formatting =======================

    // Convert a numeric anomaly ID into its AX designation.
    std::string FormatAnomalyID(int anomalyID)
    {
        // Create an independent formatting stream.
        std::ostringstream formattedID;

        // Generate the three-digit anomaly designation.
        formattedID << "AX"
            << std::right
            << std::setfill('0')
            << std::setw(3)
            << anomalyID;

        // Return the formatted anomaly designation.
        return formattedID.str();
    }

    // Remove trailing whitespace while preserving leading whitespace.
    void TrimTrailingWhitespace(std::string& text)
    {
        // Locate the final character that is not whitespace.
        const std::size_t lastCharacter =
            text.find_last_not_of(" \t\r");

        // Remove whitespace following the final character.
        if (lastCharacter != std::string::npos)
        {
            text.erase(lastCharacter + 1);
        }
        else
        {
            // Clear strings containing only whitespace.
            text.clear();
        }
    }

    // Attempt to convert a string into a valid integer.
    bool TryParseInteger(const std::string& input, int& result)
    {
        try
        {
            // Track the number of characters processed.
            std::size_t position = 0;

            // Attempt to convert the input into an integer.
            const int parsedValue = std::stoi(input, &position);

            // Allow trailing whitespace after the integer.
            while (position < input.length() &&
                std::isspace(
                    static_cast<unsigned char>(input[position])))
            {
                position++;
            }

            // Reject input containing unexpected characters.
            if (position != input.length())
            {
                return false;
            }

            // Store the successfully converted integer.
            result = parsedValue;

            return true;
        }
        catch (...)
        {
            // catch all invalid input
            return false;
        }
        
    }

    // ================= Pagination Utilities =====================

    // Calculate the valid page and its display boundaries.
    PaginationInfo CalculatePagination(
        int total_items,
        int items_per_page,
        int current_page
    )
    {
        // Prevent invalid item counts and page sizes.
        if (total_items < 0)
        {
            total_items = 0;
        }

        if (items_per_page < 1)
        {
            items_per_page = 1;
        }

        // Calculate the total number of available pages.
        int totalPages = total_items / items_per_page;

        // Include a final page for remaining items.
        if (total_items % items_per_page != 0)
        {
            totalPages++;
        }

        // Preserve at least one page for empty lists.
        if (totalPages == 0)
        {
            totalPages = 1;
        }

        // Keep the current page within valid boundaries.
        if (current_page < 0)
        {
            current_page = 0;
        }

        if (current_page >= totalPages)
        {
            current_page = totalPages - 1;
        }

        // Calculate the first item displayed on this page.
        const int startIndex =
            current_page * items_per_page;

        // Determine how many items remain available.
        const int remainingItems =
            total_items - startIndex;

        // Limit the final page to its available items.
        const int displayedItems =
            remainingItems < items_per_page
            ? remainingItems
            : items_per_page;

        // Calculate the exclusive ending index.
        const int endIndex =
            startIndex + displayedItems;

        // Return the calculated pagination information.
        return PaginationInfo{
            current_page,
            totalPages,
            startIndex,
            endIndex
        };
    }

    // Process previous-page and next-page commands.
    PaginationResult ProcessPaginationInput(
        const std::string& input,
        int& current_page,
        int total_pages
    )
    {
        // Process previous-page navigation.
        if (input == "P" || input == "p")
        {
            // Prevent navigation before the first page.
            if (current_page <= 0)
            {
                return PaginationResult::BoundaryReached;
            }

            current_page--;

            return PaginationResult::PageChanged;
        }

        // Process next-page navigation.
        if (input == "N" || input == "n")
        {
            // Prevent navigation beyond the final page.
            if (current_page >= total_pages - 1)
            {
                return PaginationResult::BoundaryReached;
            }

            current_page++;

            return PaginationResult::PageChanged;
        }

        // Allow the calling interface to process other input.
        return PaginationResult::NotNavigation;
    }

    // Display consistent pagination navigation controls.
    void DisplayPaginationNavigation(
        const PaginationInfo& pagination,
        short column,
        short& display_row
    )
    {
        // Display the current page number.
        MoveCursor(column, display_row++);

        std::cout << STEEL_BLUE
            << "Page "
            << pagination.currentPage + 1
            << " of "
            << pagination.totalPages
            << RESET;

        // Display the available navigation controls.
        MoveCursor(column, display_row++);

        // Highlight previous-page navigation when available.
        std::cout
            << (pagination.currentPage > 0
                ? ICE_BLUE
                : DARK_GRAY)
            << "[P] Previous Page"
            << RESET
            << " | ";

        // Highlight next-page navigation when available.
        std::cout
            << (pagination.currentPage <
                pagination.totalPages - 1
                ? ICE_BLUE
                : DARK_GRAY)
            << "[N] Next Page"
            << RESET
            << " | ";

        // Display the return command.
        std::cout << "[SPACE] Return";
    }

    // ================= Input Management =========================

    // Read and validate a numeric menu selection.
    int ReadMenuChoice(bool allow_space_exit)
    {
        // Store the player's console input.
        std::string input;

        // Read input using the shared menu input handler.
        if (!ReadMenuInput(input, allow_space_exit))
        {
            return -1;
        }

        // Store the converted menu selection.
        int choice = 0;

        // Validate the input using the shared integer parser.
        if (!TryParseInteger(input, choice))
        {
            return -1;
        }

        // Return the successfully validated selection.
        return choice;
    }

    // Read menu input with optional immediate Spacebar navigation.
    bool ReadMenuInput(std::string& input, bool allow_space_exit)
    {
        // Clear any previously stored input.
        input.clear();

        // Preserve standard line-based input when Spacebar exit is disabled.
        if (!allow_space_exit)
        {
            return static_cast<bool>(std::getline(std::cin, input));
        }

        // Read individual keyboard inputs.
        while (true)
        {
            const int key = _getch();

            // Ignore extended keyboard keys.
            if (key == 0 || key == 224)
            {
                _getch();
                continue;
            }

            // Return immediately when SPACE is pressed without existing input.
            if (key == ' ' && input.empty())
            {
                input = "0";
                return true;
            }

            // Finish entering the menu selection.
            if (key == '\r')
            {
                std::cout << '\n';
                return true;
            }

            // Allow the player to correct their input.
            if (key == '\b')
            {
                if (!input.empty())
                {
                    input.pop_back();
                    std::cout << "\b \b";
                }

                continue;
            }

            // Store and display printable characters.
            if (key >= 32 && key <= 126)
            {
                input += static_cast<char>(key);
                std::cout << static_cast<char>(key);
            }
        }
    }

}

