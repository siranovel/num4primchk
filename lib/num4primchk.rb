require 'ffi'
require 'ffi-compiler/loader'

#
# 素数判定ライブラリ
#
module Num4PrimChkLib
    extend FFI::Library

    ffi_lib FFI::Compiler::Loader.find('num4primchk') 
    attach_function :trialSqrtFFI,
        :CNum4PrimChk_trialSqrt, [:int], :bool
    attach_function :trialWheelFFI,
        :CNum4PrimChk_trialWheel, [:int], :bool
    attach_function :trialFermatFFI,
        :CNum4PrimChk_trialFermat, [:int], :bool
    attach_function :trialMrFFI,
        :CNum4PrimChk_trialMr, [:int], :bool
    class << self
        # ひたすら割る
        #
        # @overload trial_sqrt(n)
        #   @param [int] n nの値
        #   @return [boolean] 素数判定結果(true:素数、false:合成数)
        # @example
        #   res = Num4PrimChkLib.trial_sqrt(13)
        #   =>
        #     true
        def trial_sqrt(n)
            if 2 > n 
                return false
            end 
            return trialSqrtFFI(n)
        end
        # Wheel factorizationによる素数判定
        #
        # @overload trial_wheel(n)
        #   @param [int] n nの値
        #   @return [boolean] 素数判定結果(true:素数、false:合成数)
        # @example
        #   res = Num4PrimChkLib.trial_wheel(13)
        #   =>
        #     true
        def trial_wheel(n)
            if 2 > n 
                return false
            end 
            return trialWheelFFI(n)
        end
        # フェルマーテスト
        #
        # @overload trial_fermat(n)
        #   @param [int] n nの値
        #   @return [boolean] 素数判定結果(true:素数、false:合成数)
        # @example
        #   res = Num4PrimChkLib.trial_fermat(13)
        #   =>
        #     true
        def trial_fermat(n)
            if 2 > n 
                return false
            end 
            return trialFermatFFI(n)
        end
        # ミラーラビン素数判定
        #
        # @overload trial_mr(n)
        #   @param [int] n nの値
        #   @return [boolean] 素数判定結果(true:素数、false:合成数)
        # @example
        #   res = Num4PrimChkLib.trial_mr(13)
        #   =>
        #     true
        def trial_mr(n)
            if 2 > n 
                return false
            end 
            return trialMrFFI(n)
        end
    end
end

