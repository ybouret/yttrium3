//! \file

#ifndef Y_Ink_Image_Codec_Included
#define Y_Ink_Image_Codec_Included 1

#include "y/ink/image.hpp"
#include "y/object/counted.hpp"
#include "y/ink/image/options.hpp"
#include "y/ink/ops/convert.hpp"
#include "y/ink/ops/min-max.hpp"
#include "y/color/ramp.hpp"
#include "y/color/conversion.hpp"

namespace Yttrium
{
    namespace Ink
    {

        //______________________________________________________________________
        //
        //
        //
        //! I/O interface for Image
        //
        //
        //______________________________________________________________________
        class Codec : public CountedObject
        {
            //__________________________________________________________________
            //
            //
            // C++
            //
            //__________________________________________________________________
        protected:
            //! setup \param uid name
            template <typename UID> inline
            explicit Codec(const UID &uid) : CountedObject(), name(uid) {}

        public:
            virtual ~Codec() noexcept; //!< cleanup

            //__________________________________________________________________
            //
            //
            // Interface
            //
            //__________________________________________________________________
            //! save image into file with optional options
            virtual void  onSave(const Image  &, const String &, const Options * const) const = 0;

            //! \return image from file with optional options
            virtual Image onLoad(const String &, const Options * const)                 const = 0;



            //__________________________________________________________________
            //
            //
            // Methods
            //
            //__________________________________________________________________
            const String & key() const noexcept; //!< \return name

            void  save(const Image &, const String &,     const Options * const) const; //!< save alias
            void  save(const Image &, const char * const, const Options * const) const; //!< save alias
            Image load( const String &,     const Options * const)               const; //!< \return load alias
            Image load( const char * const, const Options * const)               const; //!< \return load alias

            //! helper to save and reload
            /**
             \param image original image
             \param fileName output file name
             \param options optional options
             \return saved and reloaded image
             */
            template <typename FILENAME> inline
            Image saveAndReload(const Image           & image,
                                const FILENAME        & fileName,
                                const Options * const   options) const
            {
                save(image,fileName,options);
                return load(fileName,options);
            }

            //! save with conversion
            /**
             \param broker   cpu broker
             \param toRGBA   return RGBA from T
             \param pixmap   source pixmap
             \param fileName output file name
             \param options  output options
             */
            template <typename T, typename TO_RGBA> inline
            void save(Broker              & broker,
                      TO_RGBA             & toRGBA,
                      const Pixmap<T>     & pixmap,
                      const String        & fileName,
                      const Options * const options) const
            {
                Image image(pixmap.w,pixmap.h);
                Ops::Convert(broker,image,toRGBA,pixmap);
                save(image,fileName,options);
            }

            //! save with conversion, alias
            /**
             \param broker   cpu broker
             \param toRGBA   return RGBA from T
             \param pixmap   source pixmap
             \param fileName output file name
             \param options  output options
             */
            template <typename T, typename TO_RGBA> inline
            void save(Broker              & broker,
                      TO_RGBA             & toRGBA,
                      const Pixmap<T>     & pixmap,
                      const char * const    fileName,
                      const Options * const options) const
            {
                const String _(fileName);
                save(broker,toRGBA,pixmap,_,options);
            }

            //! save with a color ramp and automatic scaling
            /**
             \param colorRamp precomputed color ramp
             \param broker    cpu broker
             \param pixmap    source pixmap
             \param fileName  output file name
             \param options   output options
             */
            template <typename T,typename FILENAME> inline
            void save(const Color::Ramp &   colorRamp,
                      Broker            &   broker,
                      const Pixmap<T>   &   pixmap,
                      const FILENAME    &   fileName,
                      const Options * const options) const
            {
                const Ops::PixelRange<T> px = Ops::MinMax(broker,pixmap);
                const Color::RampOf<T>   ramp(colorRamp,px.vmin,px.vmax);
                save(broker,ramp,pixmap,fileName,options);
            }



            //! convert indices to RGBA using a set of colors
            struct IndexToRGBA
            {
                const Readable<RGBA> * cmap; //!< persistent colors

                //! \return (0,0,0) if zero, cyclic values in cmap otherwise
                RGBA operator()(size_t) const noexcept;
            };

            //! save index map
            /**
             \param colorMap colors to use
             \param broker   broker
             \param pixmap   map of indices
             \param fileName output file name
             \param options  options
             */
            template <typename FILENAME>
            inline void save(const Readable<RGBA> &colorMap,
                             Broker &              broker,
                             const Pixmap<size_t> &pixmap,
                             const FILENAME       &fileName,
                             const Options * const options) const
            {
                const IndexToRGBA toRGBA = { &colorMap };
                save(broker,toRGBA,pixmap,fileName,options);
            }

            //! save gray scale
            template <typename FILENAME, typename T>
            inline void saveGrayScale(Broker          &     broker,
                                      const Pixmap<T> &     pixmap,
                                      const FILENAME  &     fileName,
                                      const Options * const options) const
            {
                save(broker, Color::Convert::ToRGBA<T>, pixmap, fileName,options);
            }


            //__________________________________________________________________
            //
            //
            // Members
            //
            //__________________________________________________________________
            const String name; //!< identifier

        private:
            Y_Disable_Copy_And_Assign(Codec); //!< discarding
        };

    }

}

#endif // !Y_Ink_Image_Codec_Included

